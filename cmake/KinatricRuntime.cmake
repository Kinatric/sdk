# Copy the DDS shared libraries required at runtime by executables that link the static SDK.
function(kinatric_copy_runtime target)
  if(WIN32)
    if(DEFINED KINATRIC_PACKAGE_ROOT)
      set(runtime_dir "${KINATRIC_PACKAGE_ROOT}/thirdparty/lib/x86_64/windows")
    else()
      set(runtime_dir "${KINATRIC_DDS_ROOT}/bin")
    endif()
    add_custom_command(TARGET ${target} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${runtime_dir}/ddsc.dll" "${runtime_dir}/ddscxx.dll" "$<TARGET_FILE_DIR:${target}>")
  endif()
endfunction()
