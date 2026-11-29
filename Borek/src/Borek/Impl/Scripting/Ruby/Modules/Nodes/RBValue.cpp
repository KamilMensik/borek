// Copyright 2024-2025 <kamilekmensik@gmail.com>

#include <cstdint>
#include <unordered_map>

#include <Include/Scripting/Ruby/mruby.h>
#include "Include/Scripting/Ruby/mrbcpp.h"

#include "Include/Scripting/Ruby/RubyEngine.h"
#include "Include/Scripting/Ruby/Modules/Nodes/RBValue.h"
#include "Include/Base/Entity.h"
#include "Include/Components/ValueComponent.h"
#include "Include/Scripting/Ruby/Modules/Nodes/RBNode.h"
#include "Include/Base/Application.h"
#include "Include/Engine/Assets/Asset.h"
#include "Include/Scripting/Ruby/Modules/RBAsset.h"
#include "Include/Scripting/Ruby/Modules/RBDatatypes.h"

namespace Borek {
namespace RBModules {

using namespace mrbcpp;

static std::unordered_map<uint32_t, uint32_t> s_SetterTranslationMap;


static inline mrb_value
ToRbValue(mrb_state* mrb, const Value& val)
{
        switch (val.type) {
        case ValueType_String:
                return mrb_str_new_cstr(mrb, val.str.Str().c_str());
        case ValueType_Bool:
                return mrb_bool_value(val.boolean);
        case ValueType_Number:
                return mrb_float_value(mrb, val.number);
        case ValueType_Int:
                return mrb_int_value(mrb, val.integer);
        case ValueType_Color: {
                mrb_value args[4] = {
                        MRB_NUM(val.color.r), MRB_NUM(val.color.g),      
                        MRB_NUM(val.color.b), MRB_NUM(val.color.a),      
                };
                return mrb_class_new_instance(mrb, 4, args, RBDatatypes::ivec4_class);
        } case ValueType_Node:
                return { Entity(val.node.entity_id).GetRubyNode() };
        case ValueType_Asset: {
                if (val.asset.asset_id == UINT32_MAX)
                        return MRB_NIL;

                AssetManager::Increment(val.asset.asset_id);
                mrb_value aid = MRB_NUM(val.asset.asset_id);
                switch (AssetManager::GetAssetType(val.asset.asset_id)) {
                case AssetType_Tex:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::tex_class);
                case AssetType_Script:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::script_class);
                case AssetType_SpriteSheet:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::spritesheet_class);
                case AssetType_Tilemap:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::tilemap_class);
                case AssetType_Sound:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::sound_class);
                case AssetType_Animation:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::animation_class);
                case AssetType_Scene:
                        return mrb_class_new_instance(mrb, 1, &aid, RBAsset::scene_class);
                }
        } default:
                return MRB_NIL;
        }
}

static MRB_FUNC(Get)
{
        mrb_value node = MRB_FUNCALL(self, "node");
        mrb_value vals = MRB_GET_IV(node, "@_vals");
        if (mrb_nil_p(vals)) return MRB_NIL;

        mrb_sym mid = mrb_get_mid(mrb);
        mrb_value eid = MRB_GET_IV(node, "@entity_id");
        if (!mrb_nil_p(eid)) {
                Entity e(SCAST<uint32_t>(mrb_integer(eid)));
                if (e.HasComponent<ValueComponent>()) {
                        Value* value = e.GetComponent<ValueComponent>().Get(Symbol::FromRB(mid));
                        if (value) {
                                mrb_value res = ToRbValue(mrb, *value);
                                mrb_hash_set(mrb, vals, mrb_symbol_value(mid), res);
                                return res;
                        }
                }
        }

        mrb_value res = mrb_hash_get(mrb, vals, mrb_symbol_value(mid));

        if (mrb_nil_p(res)) {
                mrb_raise(mrb, E_NOMETHOD_ERROR, "");
                return MRB_NIL;
        }

        return res;
}

static MRB_FUNC(Set)
{
        auto it = s_SetterTranslationMap.find(mrb_get_mid(mrb));
        if (it == s_SetterTranslationMap.end()) {
                mrb_raise(mrb, E_NOMETHOD_ERROR, "");
                return MRB_NIL;
        }

        mrb_value node = MRB_FUNCALL(self, "node");
        mrb_value hash = MRB_GET_IV(node, "@_vals");
        mrb_sym key_sym = it->second;
        mrb_value key = mrb_symbol_value(key_sym);

        if (!mrb_hash_key_p(mrb, hash, key)) {
                mrb_raise(mrb, E_NOMETHOD_ERROR, "");
                return MRB_NIL;
        }

        mrb_value arg = MRB_ARG1;
        mrb_value eid = MRB_GET_IV(node, "@entity_id");
        if (!mrb_nil_p(eid)) {
                Entity e(SCAST<uint32_t>(mrb_integer(eid)));
                if (e.HasComponent<ValueComponent>()) {
                        Value* value = e.GetComponent<ValueComponent>().Get(Symbol::FromRB(key_sym));
                        if (value) {
                                switch (value->type) {
                                case ValueType_String:
                                        if (mrb_string_p(arg))
                                                value->str = Symbol(mrb_str_to_cstr(mrb, arg));
                                        break;
                                case ValueType_Bool:
                                        value->boolean = mrb_bool(arg);
                                        break;
                                case ValueType_Int:
                                        value->integer = mrb_integer(arg);
                                        break;
                                case ValueType_Number:
                                        value->number = mrb_integer_p(arg) ? SCAST<double>(mrb_integer(arg))
                                                                           : mrb_float(arg);
                                        break;
                                case ValueType_Color:
                                        if (mrb_type(arg) == MRB_TT_ISTRUCT) {
                                                auto* color = MRB_ISTRUCT_VAL(arg, glm::ivec4);
                                                value->color = Color(SCAST<uint8_t>(color->x),
                                                                     SCAST<uint8_t>(color->y),
                                                                     SCAST<uint8_t>(color->z),
                                                                     SCAST<uint8_t>(color->w));
                                        }
                                        break;
                                case ValueType_Node: {
                                        mrb_sym eid_sym = mrb_intern_lit(mrb, "@entity_id");
                                        if (mrb_obj_iv_defined(mrb, mrb_obj_ptr(arg), eid_sym)) {
                                                uint32_t id = SCAST<uint32_t>(mrb_integer(mrb_obj_iv_get(mrb, mrb_obj_ptr(arg), eid_sym)));
                                                value->node.entity_id = id;
                                                value->node.path = Entity(id).GetNameSym();
                                        }
                                        break;
                                }
                                case ValueType_Asset:
                                        if (mrb_type(arg) == MRB_TT_DATA) {
                                                uint32_t id = SCAST<uint32_t>(RCAST<uint64_t>(DATA_PTR(arg)));
                                                if (value->asset.asset_id != UINT32_MAX)
                                                        AssetManager::Decrement(value->asset.asset_id);
                                                value->asset.path = Symbol(AssetManager::GetPath(id));
                                                value->asset.asset_id = id;
                                                AssetManager::Increment(id);
                                        }
                                        break;
                                }
                                value->modified = true;
                        }
                }
        }

        mrb_hash_set(mrb, hash, key, arg);

        return MRB_NIL;
}

void
RBValue::InitAccessors(mrb_value self)
{
        mrb_state* mrb = Application::GetRubyEngine().GetRubyVM();
        Class& cls = RBNode::node_class;
        Module& mdl = RBNode::node_module;

        Entity e(mrb_fixnum(MRB_GET_IV(self, "@entity_id")));
        auto& vc = e.GetComponent<ValueComponent>();
        mrb_value hash = mrb_hash_new(mrb);
        if (mrb->exc) {
                mrb_print_error(mrb);
        }

        MRB_SET_IV(self, "@_vals", hash);

        for (auto& value : vc) {
                Symbol getter_sym = value.name;
                Symbol setter_sym (getter_sym.Str() + '=');

                mrb_hash_set(mrb, hash, mrb_symbol_value(value.name.RBSym()),
                             ToRbValue(mrb, value));

                if (s_SetterTranslationMap.contains(setter_sym.RBSym()))
                        continue;

                s_SetterTranslationMap[setter_sym.RBSym()] = getter_sym.RBSym();

                mrb_define_method(mrb, cls, getter_sym.Str().c_str(), Get, FuncArgs());
                mrb_define_method(mrb, mdl, getter_sym.Str().c_str(), Get, FuncArgs());

                mrb_define_method(mrb, cls, setter_sym.Str().c_str(), Set,
                                  FuncArgs().Required(1));
                mrb_define_method(mrb, mdl, setter_sym.Str().c_str(), Set,
                                  FuncArgs().Required(1));
        }
}

}  // namespace RBModules
}  // namespace vm
