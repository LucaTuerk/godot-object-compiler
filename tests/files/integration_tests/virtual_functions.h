/**************************************************************************/
/* virtual_functions.h                                                    */
/*                        ___  ___  ___   ___ _____                       */
/*                       / __|/ _ \|   \ / _ \_   _|                      */
/*                      | (_ | (_) | |) | (_) || |                        */
/*                       \___|\___/|___/ \___/ |_|                        */
/*   ___  ___    _ ___ ___ _____    ___ ___  __  __ ___ ___ _    ___ ___  */
/*  / _ \| _ )_ | | __/ __|_   _|  / __/ _ \|  \/  | _ \_ _| |  | __| _ \ */
/* | (_) | _ \ || | _| (__  | |   | (_| (_) | |\/| |  _/| || |__| _||   / */
/*  \___/|___/\__/|___\___| |_|    \___\___/|_|  |_|_| |___|____|___|_|_\ */
/*                                                                        */
/*              This file is part of godot-object-compiler                */
/*                  Copyright (c) 2026 Luca Ian Tuerk                     */
/**************************************************************************/
/*                            MIT LICENCE                                 */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/
#pragma once

#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/resource.hpp"
#include "godot_cpp/variant/aabb.hpp"
#include "godot_cpp/variant/array_helpers.hpp"
#include "godot_cpp/variant/basis.hpp"
#include "godot_cpp/variant/callable_custom.hpp"
#include "godot_cpp/variant/char_string.hpp"
#include "godot_cpp/variant/color.hpp"
#include "godot_cpp/variant/plane.hpp"
#include "godot_cpp/variant/projection.hpp"
#include "godot_cpp/variant/quaternion.hpp"
#include "godot_cpp/variant/rect2.hpp"
#include "godot_cpp/variant/rect2i.hpp"
#include "godot_cpp/variant/transform2d.hpp"
#include "godot_cpp/variant/transform3d.hpp"
#include "godot_cpp/variant/typed_array.hpp"
#include "godot_cpp/variant/typed_dictionary.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/variant_internal.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include "godot_cpp/variant/vector4.hpp"
#include "godot_cpp/variant/vector4i.hpp"
#include "virtual_functions.generated.h"

using namespace godot;

namespace Tests
{

    GODOT_CLASS();

    class VirtualFunctions : Node
    {
        GODOT_GENERATED_BODY();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        AABB aabb_function();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        Array array_function();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        TypedArray<Resource> typed_array_function();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        Basis basis_function();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        bool bool_function();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        Callable callable_function();

        GODOT_FUNCTION(ScriptVirtual, PublicVirtualCall);
        Color color_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        Dictionary dictionary_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        TypedDictionary<int, Resource> typed_dictionary_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        float float_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        real_t real_t_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        double double_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        int int_function();

        GODOT_FUNCTION(ScriptVirtual, ProtectedVirtualCall);
        long long_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        NodePath node_path_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Object* object_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedByteArray packed_byte_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedColorArray packed_color_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedFloat32Array packed_float32_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedFloat64Array packed_float64_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedInt32Array packed_int32_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedInt64Array packed_int64_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedStringArray packed_string_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedVector2Array packed_vector2_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedVector3Array packed_vector3_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        PackedVector4Array packed_vector4_array_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Plane plane_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Projection projection_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Quaternion quaternion_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Rect2 rect2_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Rect2i rect2i_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Signal signal_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        String string_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        StringName string_name_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Transform2D transform2D_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Transform3D transform3D_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Vector2 vector2_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Vector2i vector2i_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Vector3 vector3_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Vector3i vector3i_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Vector4 vector4_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Vector4i vector4i_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Node* node_function();

        GODOT_FUNCTION(ScriptVirtual, PrivateVirtualCall);
        Ref<Resource> resource_function();
    };
} // namespace Tests
GODOT_GENERATED_GLOBAL();
