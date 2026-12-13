/**************************************************************************/
/* godot_virtual.cpp                                                      */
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

#include "godot_virtual.h"

#include "library/tree/syntax/identifier.h"
#include "library_godot/generated_assumptions/parameter_types.h"

namespace GodotObjectCompiler
{

    String GodotVirtualParameterType::get_return_type()
    {
        return "GOC_Virtual";
    }

    Vector<String> GodotVirtualParameterType::get_value_names()
    {
        return {"NoVirtual", "ScriptVirtual", "ScriptVirtualRequired"};
    }

    Vector<IAttributeParameterType::Argument> GodotVirtualParameterType::get_arguments()
    {
        return {};
    }

    bool GodotVirtualArgument::is_script_virtual() const
    {
        const Ref<Identifier> identifier = find_child<Identifier>();
        PANIC_COND(!identifier, "Invalid GodotVirtualArgument");

        return identifier->name != AssumedParameterValues::NoVirtual();
    }

    bool
    GodotVirtualCallAccessSpecifierArgument::get_specifier(AccessSpecifier::Type& r_specifier) const
    {
        const Ref<Identifier> identifier = find_child<Identifier>();
        PANIC_COND(!identifier, "Invalid GodotVirtualCallAccessSpecifierArgument");

        if (identifier->name == PublicVirtualCall) {
            r_specifier = AccessSpecifier::Type::PUBLIC;
            return true;
        }

        if (identifier->name == ProtectedVirtualCall) {
            r_specifier = AccessSpecifier::Type::PROTECTED;
            return true;
        }

        if (identifier->name == PrivateVirtualCall) {
            r_specifier = AccessSpecifier::Type::PRIVATE;
            return true;
        }

        return false;
    }

    bool GodotVirtualArgument::is_required() const
    {
        const Ref<Identifier> identifier = find_child<Identifier>();
        PANIC_COND(!identifier, "Invalid GodotVirtualArgument");

        return identifier->name == AssumedParameterValues::ScriptVirtualRequired();
    }

    String GodotVirtualCallAccessSpecifierParameterType::get_return_type()
    {
        return "GOC_VirtualCallAccessSpecifier";
    }

    Vector<String> GodotVirtualCallAccessSpecifierParameterType::get_value_names()
    {
        return {
            GodotVirtualCallAccessSpecifierArgument::PublicVirtualCall,
            GodotVirtualCallAccessSpecifierArgument::ProtectedVirtualCall,
            GodotVirtualCallAccessSpecifierArgument::PrivateVirtualCall,
        };
    }

    Vector<IAttributeParameterType::Argument>
    GodotVirtualCallAccessSpecifierParameterType::get_arguments()
    {
        return {};
    }

} // namespace GodotObjectCompiler
