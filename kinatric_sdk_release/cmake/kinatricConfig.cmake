get_filename_component(KINATRIC_PACKAGE_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_SYSTEM_NAME STREQUAL "Android")
  if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/KinatricPortableConfig.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/KinatricPortableConfig.cmake")
  else()
    set(kinatric_FOUND FALSE)
    set(kinatric_NOT_FOUND_MESSAGE "The native libraries for ${CMAKE_SYSTEM_NAME} are not present in this release")
  endif()
  return()
endif()
include(CMakeFindDependencyMacro)
find_dependency(Threads)
if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "This prebuilt Kinatric package is Windows x64; build the source SDK for other platforms")
endif()
if(NOT MSVC)
  message(FATAL_ERROR "This Kinatric package uses the MSVC x64 C++ ABI; MinGW is not compatible")
endif()
if(NOT CMAKE_CXX_COMPILER_ARCHITECTURE_ID STREQUAL "x64")
  set(kinatric_FOUND FALSE)
  set(kinatric_NOT_FOUND_MESSAGE "The Windows SDK requires an x86_64 target")
  return()
endif()
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  message(FATAL_ERROR "Kinatric prebuilt libraries use Release C++ ABI. Select Release or RelWithDebInfo")
endif()
set(_kinatric_dds_include "${KINATRIC_PACKAGE_ROOT}/thirdparty/include/x86_64/windows")
if(NOT TARGET kinatric::ddsc)
  add_library(kinatric::ddsc SHARED IMPORTED)
  set_target_properties(kinatric::ddsc PROPERTIES
    IMPORTED_IMPLIB "${KINATRIC_PACKAGE_ROOT}/thirdparty/lib/x86_64/windows/ddsc.lib"
    IMPORTED_LOCATION "${KINATRIC_PACKAGE_ROOT}/thirdparty/lib/x86_64/windows/ddsc.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${_kinatric_dds_include}")
endif()
if(NOT TARGET kinatric::ddscxx)
  add_library(kinatric::ddscxx SHARED IMPORTED)
  set_target_properties(kinatric::ddscxx PROPERTIES
    IMPORTED_IMPLIB "${KINATRIC_PACKAGE_ROOT}/thirdparty/lib/x86_64/windows/ddscxx.lib"
    IMPORTED_LOCATION "${KINATRIC_PACKAGE_ROOT}/thirdparty/lib/x86_64/windows/ddscxx.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${_kinatric_dds_include}/ddscxx;${_kinatric_dds_include}/ddsc"
    INTERFACE_LINK_LIBRARIES kinatric::ddsc)
endif()
if(NOT TARGET kinatric::sdk)
  add_library(kinatric::sdk STATIC IMPORTED)
  set_target_properties(kinatric::sdk PROPERTIES
    IMPORTED_LOCATION "${KINATRIC_PACKAGE_ROOT}/lib/x86_64/windows/kinatric_sdk.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${KINATRIC_PACKAGE_ROOT}/include"
    INTERFACE_LINK_LIBRARIES "kinatric::ddscxx;kinatric::ddsc;Threads::Threads"
    INTERFACE_COMPILE_FEATURES cxx_std_17)
  add_library(kinatric_sdk2 INTERFACE IMPORTED)
  set_property(TARGET kinatric_sdk2 PROPERTY INTERFACE_LINK_LIBRARIES kinatric::sdk)
endif()
include("${CMAKE_CURRENT_LIST_DIR}/KinatricRuntime.cmake")
set(kinatric_FOUND TRUE)
set(kinatric_VERSION 2.3.0)
