Example
=======

godot-object-compiler provides macros that guide the code generator and allows you to expose Godot Object derived classes and their properties, methods and signals to the engine.

Classes
~~~~~~~

.. code-block:: C++

    #include "godot_object_compiler/macros.h"
    #include "example_node.generated.h"

    GODOT_CLASS();
    class ExampleNode : public Node3D {
        GODOT_GENERATED_BODY();ş
    };

A class can be marked as a godot class so it is considered by the generators. Within the class body we add a generated body macro. This hook is used by godot-object-compiler to inject definitions into the class, such as getters and setters and other additional methods.

Check out :doc:`../macros/GODOT_CLASS` and :doc:`../macros/GODOT_GENERATED_BODY` for more information.

Properties
~~~~~~~~~~

Next we might want to expose a bunch of properties. If needed we can always provide our own property hints and property usages within the macro parameters.

.. code-block:: C++

    GODOT_PROPERTY(HintGlobalDir());
    String global_path;

    GODOT_PROPERTY(HintRange("0.0,1.0,0.01"));
    float range;

.. NOTE::

    godot-object-compiler provides convenience functions for all possible hint and usage values parsed directly from the godot-cpp library your linking to.

While properties are always public within the engine, we can modify the access specifier of the generated getters and setters for access within our extension.

.. code-block:: C++

    GODOT_PROPERTY(PublicGet, PrivateSet);
    int cpp_private_property;


It is also possible to expose Godot Object types and typed collections.

.. code-block:: C++

    GODOT_PROPERTY();
    TypedDictionary<int, Texture2D> textures;

    GODOT_PROPERTY();
    Ref<Texture2D> texture;

    GODOT_PROPERTY();
    Node3D *target_node = nullptr;

Check out :doc:`../macros/GODOT_PROPERTY` for more information.

Signals
~~~~~~~

If we want to add a signal we add a void method definition and mark it as a signal. This will register the signal with the appropriate method signature and generate an implementation for this method which can be used to emit the signal.

.. code-block:: C++

    GODOT_SIGNAL();
    void example_signal(int p_param);


Functions
~~~~~~~~~

godot-object-compiler can also expose regular functions to the engine, and script virtual functions can be bound with a simple tag.

.. code-block:: C++

    GODOT_FUNCTION();
    Node *exposed_function();

    GODOT_FUNCTION(ScriptVirtual);
    int virtual_function(Node *p_param);

    GODOT_FUNCTION();
    static int static_function();

Check out :doc:`../macros/GODOT_SIGNAL` for more information.

Enums
~~~~~

Lets say we want to add a flags property to our node. We can add a marked enum to the class body, and specify that we would like this enum to be treated as flags in the macro parameters.

.. code-block:: C++

    GODOT_ENUM(EnumFlags);
    enum ExampleFlags {
        FLAG_A = 1 << 0,
        FLAG_B = 1 << 1,
        FLAG_C = 1 << 2,
    };

Next we add the property. godot-object-compiler queries the enum type and generates appropriate code to expose this property with the property hint to bind the enum names and values.

.. code-block:: C++

    GODOT_PROPERTY();
	ExampleFlags flags = FLAG_A;


Last but not least we add a generated global macro outside the class body. godot-object-compiler uses this hook to generate code that needs to be added in the global namespace such as the enum variant cast macros.

.. code-block:: C++

    GODOT_GENERATED_GLOBAL();

Check out :doc:`../macros/GODOT_ENUM` and :doc:`../macros/GODOT_GENERATED_GLOBAL` for more information.

Usage
~~~~~

godot-object-compiler can directly init extensions using the CMake build system with the following command.

.. code-block:: sh

    $ goc init extension <folder>

You can then run the build the usual way.

.. code-block:: sh

    $ mkdir build
    $ cmake ..
    $ cmake --build .

The generated CMakeLists.txt will automatically download the required goc binary into the tools folder of the generated
extension. This allows you to share the extension with others who do not have godot-object-compiler set up.

SConstruct Integration
^^^^^^^^^^^^^^^^^^^^^^

godot-object-compiler also comes with SCons scripts if this is your preferred build system. The tools can be written to a local
folder using:

.. code-block:: sh

    $ goc init tools <folder>

Support for SCons is not up to par with the CMake implementation and should be seen as an example implementation. If you improved
the scripts feel invited to open a PR.

Check out :doc:`../integrations/SConstruct` for more information.

Command Line Usage
^^^^^^^^^^^^^^^^^^

You can also use godot-object-compiler as a CLI tool to manually generate the sources or build your own integrations. Execute

.. code-block:: sh

    $ goc help


To show usage info or consult the :doc:`../cli/index` documentation.
