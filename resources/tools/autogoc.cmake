function(setup_godot_object_compiler GOC_VERSION TOOL_DIR)
  if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    set(EXEC_ENDING "")
    set(PLATFORM_FOLDER "linux")
    set(GOC_PLATFORM "linux.x86_64")
  elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin")
    set(EXEC_ENDING "")
    set(PLATFORM_FOLDER "macos")
    set(GOC_PLATFORM "macos.universal")
  elseif(CMAKE_HOST_SYSTEM_NAME STREQUAL "Windows")
    set(EXEC_ENDING ".exe")
    set(PLATFORM_FOLDER "windows")
    set(GOC_PLATFORM "win64")
  endif()

  set(GOC_BASE_URL "https://github.com/LucaTuerk/godot-object-compiler")
  set(GOC_DOWNLOAD_URL ${GOC_BASE_URL}/releases/download/${GOC_VERSION}/goc_${GOC_VERSION}-${GOC_PLATFORM}.zip)
  set(GOC_ARCHIVE ${TOOL_DIR}/goc.zip)
  set(GOC_EXECUTABLE ${TOOL_DIR}/goc_${GOC_VERSION}${EXEC_ENDING})

  if(NOT EXISTS ${GOC_EXECUTABLE})
    file(DOWNLOAD ${GOC_DOWNLOAD_URL} ${GOC_ARCHIVE} SHOW_PROGRESS)
    file(ARCHIVE_EXTRACT INPUT ${GOC_ARCHIVE} DESTINATION ${TOOL_DIR})
    file(REMOVE ${GOC_ARCHIVE})
    file(RENAME ${TOOL_DIR}/${PLATFORM_FOLDER}/goc${EXEC_ENDING} ${GOC_EXECUTABLE})
    file(CHMOD ${GOC_EXECUTABLE} PERMISSIONS OWNER_EXECUTE OWNER_READ OWNER_WRITE)
    file(REMOVE ${TOOL_DIR}/${PLATFORM_FOLDER})
  endif()

  set(ENV{GOC_EXECUTABLE} ${GOC_EXECUTABLE})
endfunction()

function(target_autogoc TARGET ROOT_DIR)
  get_target_property(SOURCE_DIR ${TARGET} SOURCE_DIR)
  get_target_property(BINARY_DIR ${TARGET} BINARY_DIR)
  get_target_property(SOURCES ${TARGET} SOURCES)
  get_target_property(INCLUDE_DIRECTORIES ${TARGET} INCLUDE_DIRECTORIES)

  set(GOC_GENERATED_DIR ${BINARY_DIR}/.goc/generated)
  set(GOC_GENERATED_FILES "")
  list(APPEND GOC_GENERATED_FILES ${GOC_GENERATED_DIR}/generated_register_types.h)
  list(APPEND GOC_GENERATED_FILES ${GOC_GENERATED_DIR}/generated_register_types.cpp)
  foreach (SOURCE_PATH ${SOURCES})
    cmake_path(RELATIVE_PATH SOURCE_PATH BASE_DIRECTORY ${ROOT_DIR} OUTPUT_VARIABLE RELATIVE)
    cmake_path(REPLACE_EXTENSION RELATIVE "generated.h" OUTPUT_VARIABLE GENERATED_H)
    cmake_path(REPLACE_EXTENSION RELATIVE "generated.cpp" OUTPUT_VARIABLE GENERATED_CPP)
    list(APPEND GOC_GENERATED_FILES ${GOC_GENERATED_DIR}/${GENERATED_H})
    list(APPEND GOC_GENERATED_FILES ${GOC_GENERATED_DIR}/${GENERATED_CPP})
  endforeach ()

  if (TARGET godot-cpp)
    get_target_property(GODOT_CPP_INCLUDE_DIRECTORIES godot-cpp INCLUDE_DIRECTORIES)
  else ()
    message(FATAL_ERROR "AUTOGOC: target godot-cpp not found.")
  endif ()

  if (NOT DEFINED GODOTCPP_GDEXTENSION_API_FILE)
    get_target_property(GODOT_CPP_SOURCE_DIR godot-cpp SOURCE_DIR)
    if (GODOTCPP_API_VERSION)
      string(REPLACE "." "-" GODOTCPP_API_VERSION_DASHED "${GODOTCPP_API_VERSION}")
      set(GODOTCPP_GDEXTENSION_API_FILE ${GODOT_CPP_SOURCE_DIR}/gdextension/extension_api-${GODOTCPP_API_VERSION_DASHED}.json)
    else ()
      set(GODOTCPP_GDEXTENSION_API_FILE ${GODOT_CPP_SOURCE_DIR}/gdextension/extension_api.json)
    endif ()
  endif ()

  if (NOT DEFINED GODOTCPP_GDEXTENSION_API_FILE)
    message(FATAL_ERROR "AUTOGOC: Failed to determine the extension api file to use. Set either GODOTCPP_GDEXTENSION_API_FILE or GODOTCPP_API_VERSION")
  endif ()

  list(JOIN INCLUDE_DIRECTORIES "," INCLUDE_JOINED)
  list(JOIN SOURCES "," SOURCES_JOINED)
  list(JOIN GODOT_CPP_INCLUDE_DIRECTORIES "," GODOT_CPP_INCLUDE_DIRECTORIES_JOINED)

  if (TARGET goc)
    set(GOC_EXECUTABLE "$<TARGET_FILE:goc>")
  elseif (DEFINED ENV{GOC_EXECUTABLE})
    set(GOC_EXECUTABLE $ENV{GOC_EXECUTABLE})
  else ()
    message(FATAL_ERROR "AUTOGOC: goc executable not found\n"
                "Please set GOC_EXECUTABLE environment variable to the path of the goc executable\n"
                "If you have the goc repository cloned, you can alternatively add the target subdirectory using add_subdirectory(<path_to_goc_repository>).\n"
        )
  endif ()

  if (DEFINED GOC_EXECUTABLE)
    message("GOC: Using goc executable ${GOC_EXECUTABLE}")
    add_custom_target(RunGOC
                SOURCES ${SOURCES}
                BYPRODUCTS ${GOC_GENERATED_FILES}
                COMMAND ${GOC_EXECUTABLE} generate
                -PT=GDExtension
                -R=${ROOT_DIR}
                -P=.goc
                -C=.goc/cache
                -G=.goc/generated
                -I=${INCLUDE_JOINED}
                -S=${SOURCES_JOINED}
                -GPP=${GODOT_CPP_INCLUDE_DIRECTORIES_JOINED}
                -E=${GODOTCPP_GDEXTENSION_API_FILE}
                -CXX=${CMAKE_CXX_COMPILER}
                WORKING_DIRECTORY ${BINARY_DIR}
                DEPENDS ${GOC_EXECUTABLE} godot-cpp generate_bindings ${SOURCES}
                COMMENT "GOC: Generating Bindings"
        )
  endif ()

  target_include_directories(${TARGET} PRIVATE
            ${GOC_GENERATED_DIR}
    )

  add_dependencies(${TARGET} RunGOC)
  target_sources(${TARGET}
            PRIVATE
            ${GOC_GENERATED_FILES}
    )
endfunction()
