// Copyright 2024-2025 <kamilekmensik@gmail.com>

#pragma once

#include "Include/Scripting/Ruby/Modules/RBModule.h"
#include "Include/Scripting/Ruby/mrbcpp.h"

namespace Borek {
namespace RBModules {

class RBTagComponent : RBModule {
public:
        static void Init(class RubyEngine& vm);
        static mrbcpp::Class tag_component_class;
};

}  // namespace RBModules
}  // namespace Borek
