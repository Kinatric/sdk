function(kinatric_import_dds library_dir include_dir)
  if(ANDROID)
    set(library_type STATIC)
    set(library_suffix .a)
    set(system_libraries dl)
  else()
    set(library_type SHARED)
    set(library_suffix .so.0)
    find_package(Threads REQUIRED)
    set(system_libraries Threads::Threads)
  endif()

  foreach(component IN ITEMS ddsc ddscxx)
    set(library "${library_dir}/lib${component}${library_suffix}")
    if(NOT EXISTS "${library}")
      message(FATAL_ERROR "Missing Cyclone DDS library: ${library}")
    endif()
    add_library(kinatric::${component} ${library_type} IMPORTED)
    set_target_properties(kinatric::${component} PROPERTIES IMPORTED_LOCATION "${library}")
  endforeach()

  set_target_properties(kinatric::ddsc PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${include_dir}"
    INTERFACE_LINK_LIBRARIES "${system_libraries}")
  set_target_properties(kinatric::ddscxx PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${include_dir}/ddscxx"
    INTERFACE_LINK_LIBRARIES kinatric::ddsc)
endfunction()
