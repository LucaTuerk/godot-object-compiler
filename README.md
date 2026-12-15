<div align='center'>
	<a href="https://github.com/LucaTuerk/godot-object-compiler/actions/workflows/workflow.yml">
	 <img src="https://github.com/LucaTuerk/godot-object-compiler/actions/workflows/workflow.yml/badge.svg"/>
	</a>
	<a href="https://godot-object-compiler.readthedocs.io/latest/">
	 <img src="https://app.readthedocs.org/projects/godot-object-compiler/badge/?version=latest"/>
	</a>
    <a href="https://sonarcloud.io/project/overview?id=LucaTuerk_godot-object-compiler">
      <img src="https://sonarcloud.io/api/project_badges/measure?project=LucaTuerk_godot-object-compiler&metric=alert_status"/>
    </a>
	<a href="https://codecov.io/github/LucaTuerk/godot-object-compiler">
	 <img src="https://codecov.io/github/LucaTuerk/godot-object-compiler/graph/badge.svg?token=19TG160YEM"/>
	</a>
	<a href="https://opensource.org/licenses/MIT">
	 <img src="https://img.shields.io/badge/License-MIT-yellow.svg"/>
	</a>
</div>


[<img src="./docs/img/logo_header.svg" width="100%" />](./docs/img/logo_header.svg)


<p align='center'>
godot-object-compiler is a <b>code generation tool for GDExtensions</b>. It generates bindings and other builderplate code for <b>efficent development in C++</b> while maintaining full configurability via <b>expressive macros</b> generated directly from the godot-cpp source used to build your extension.
</p>

# Example

godot-object-compiler provides macros that guide the code generator and allows you to expose Godot Object derived classes and their
properties, methods and signals to the engine.

### Classes

```cpp
#include "godot_object_compiler/macros.h"
#include "example_node.generated.h"

GODOT_CLASS();
class ExampleNode : public Node3D {
	GODOT_GENERATED_BODY();

    ...
};
```

A class can be marked as a godot class so it is considered by the generators. Within the class body we add a generated
body macro. This hook is used by godot-object-compiler to inject definitions into the class, such as getters and setters and other
additional methods.

### Properties

Next we might want to expose a bunch of properties. If needed we can always provide our own property hints and property
usages within the macro parameters.

```cpp

    GODOT_PROPERTY(HintGlobalDir());
    String global_path;

    GODOT_PROPERTY(HintRange("0.0,1.0,0.01"));
    float range;

```

> [!NOTE]
> godot-object-compiler provides convenience functions for all possible hint and usage values parsed directly from the godot-cpp library
> your linking to.

While properties are always public within the engine, we can modify the access specifier of the generated getters and
setters for access within our extension.

```cpp
    GODOT_PROPERTY(PublicGet, PrivateSet);
    int cpp_private_property;

```

It is also possible to expose Godot Object types and typed collections.

```cpp

    GODOT_PROPERTY();
    TypedDictionary<int, Texture2D> textures;

    GODOT_PROPERTY();
    Ref<Texture2D> texture;

    GODOT_PROPERTY();
    Node3D *target_node = nullptr;
```

### Signals

If we want to add a signal we add a void method definition and mark it as a signal. This will register the signal with
the appropriate method signature and generate an implementation for this method which can be used to emit the signal.

```cpp

    GODOT_SIGNAL();
	void example_signal(int p_param);

```

### Functions

godot-object-compiler can also expose regular functions to the engine, and script virtual functions can be bound with a simple tag.

```cpp

    GODOT_FUNCTION();
	Node *exposed_function();

	GODOT_FUNCTION(ScriptVirtual);
	int virtual_function(Node *p_param);

	GODOT_FUNCTION();
	static int static_function();

```

### Enums

Lets say we want to add a flags property to our node. We can add a marked enum to the class body, and specify that we
would like this enum to be treated as flags in the macro parameters.

```cpp

    GODOT_ENUM(EnumFlags);
	enum ExampleFlags {
		FLAG_A = 1 << 0,
		FLAG_B = 1 << 1,
		FLAG_C = 1 << 2,
	};

```

Next we add the property. godot-object-compiler queries the enum type and generates appropriate code to expose this property with the
property hint to bind the enum names and values.

```cpp

    GODOT_PROPERTY();
	ExampleFlags flags = FLAG_A;

```

Last but not least we add a generated global macro outside the class body. godot-object-compiler uses this hook to generate code that
needs to be added in the global namespace such as the enum variant cast macros.

```cpp

GODOT_GENERATED_GLOBAL();

```

# Usage

godot-object-compiler can directly init extensions using the CMake build system with the following command.

```cmd
goc init extension <folder>
```

You can then run the build the usual way.

```cmd
mkdir build
cd build
cmake ..
cmake --build . 
```

The required goc binary will be downloaded into the tools folder of the generated
extension. This allows you to share the extension with others who do not have godot-object-compiler set up.

## Command Line Usage

You can also use godot-object-compiler as a CLI tool to manually generate the sources or build your own integrations. Execute

```cmd
goc help
```

To show usage info or consult the documentation.

___

<div align='center'>
	<a href="https://ko-fi.com/lucaiantuerk">
	 <img src="https://img.shields.io/badge/Ko--fi-F16061?style=for-the-badge&logo=ko-fi&logoColor=white"/>
	</a>
</div>
