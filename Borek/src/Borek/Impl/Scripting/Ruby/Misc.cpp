// Copyright 2024-2025 <kamilekmensik@gmail.com>
// Because mruby doesnt want to allow some of its internal methods exposed :/

#include <iostream>
#include <sstream>
#include <string>

#include <Include/Scripting/Ruby/mruby.h>

#include "Include/Scripting/Ruby/Misc.h"
#include "Include/Base/Application.h"

namespace Borek {

static mrb_value
mrb_exc_mesg_get_(mrb_state *mrb, struct RException *exc)
{
  if (exc->mesg == NULL) return mrb_nil_value();
  return mrb_obj_value(exc->mesg);
}

static mrb_bool
class_ptr_p(mrb_value obj)
{
  switch (mrb_type(obj)) {
  case MRB_TT_CLASS:
  case MRB_TT_SCLASS:
  case MRB_TT_MODULE:
    return TRUE;
  default:
    return FALSE;
  }
}

static mrb_value
class_name_str(mrb_state *mrb, struct RClass* c)
{
  mrb_value path = mrb_class_path(mrb, c);
  if (mrb_nil_p(path)) {
    path = c->tt == MRB_TT_MODULE ? mrb_str_new_lit(mrb, "#<Module:") :
                                    mrb_str_new_lit(mrb, "#<Class:");
    mrb_str_cat_str(mrb, path, mrb_ptr_to_str(mrb, c));
    mrb_str_cat_lit(mrb, path, ">");
  }
  return path;
}

static mrb_value
mrb_mod_to_s_(mrb_state *mrb, mrb_value klass)
{
  if (mrb_sclass_p(klass)) {
    mrb_value v = mrb_iv_get(mrb, klass, MRB_SYMBOL("__attached__"));
    mrb_value str = mrb_str_new_lit(mrb, "#<Class:");

    if (class_ptr_p(v)) {
      mrb_str_cat_str(mrb, str, mrb_inspect(mrb, v));
    }
    else {
      mrb_str_cat_str(mrb, str, mrb_any_to_s(mrb, v));
    }
    return mrb_str_cat_lit(mrb, str, ">");
  }
  else {
    return class_name_str(mrb, mrb_class_ptr(klass));
  }
}

static mrb_value
mrb_exc_get_output_(mrb_state *mrb, struct RObject *exc)
{
  mrb_value cname = mrb_mod_to_s_(mrb, mrb_obj_value(mrb_class_real(exc->c)));
  mrb_value mesg = mrb_exc_mesg_get_(mrb, (struct RException*)exc); /* string or nil */
  return (mrb_nil_p(mesg)||RSTRING_LEN(mesg)==0) ? cname : mrb_format(mrb, "%v (%v)", mesg, cname);
}

std::string get_mrb_exc_text()
{
        std::stringstream res;

        mrb_state* mrb = Application::GetRubyEngine().GetRubyVM();
        RObject* exc = mrb->exc;
        if (!exc)
                return "";

        int ai = mrb_gc_arena_save(mrb);
        mrb->exc = NULL;
        mrb_value bt_val = mrb_funcall(mrb, mrb_obj_value(exc), "backtrace", 0);
        mrb->exc = exc;

        struct RArray *ary = mrb_array_p(bt_val) ? mrb_ary_ptr(bt_val) : NULL;
        mrb_int n = ary ? ARY_LEN(ary) : 0;

        if (n != 0) {
                mrb_value btline;

                res << "trace (most recent call last):\n";
                for (mrb_int i=n-2; i>0; i--) {
                        btline = ARY_PTR(ary)[i];
                        if (mrb_string_p(btline)) {
                                res << "[" << i << "] ";
                                res << RSTRING_PTR(btline) << "\n";
                        }
                }

                btline = ARY_PTR(ary)[0];
                if (mrb_string_p(btline)) {
                        res << "[0] " << RSTRING_PTR(btline) << ": ";
                }
        } else {
                res << "(unknown):0: ";
        }

        if (exc == mrb->nomem_err) {
                res << "Out of memory (NoMemoryError)\n";
        } else {
                mrb_value output = mrb_exc_get_output_(mrb, exc);
                res << RSTRING_PTR(output) << '\n';
        }

        mrb_gc_arena_restore(mrb, ai);
        return res.str();
}

}  // namespace Borek
