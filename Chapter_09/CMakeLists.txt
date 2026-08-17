file(GLOB program_dirs
    LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/*"
)

foreach(program_dir ${program_dirs})
    if(IS_DIRECTORY ${program_dir})
        get_filename_component(exec_name ${program_dir} NAME)
        add_executable(${exec_name})
        target_include_directories(${exec_name} PRIVATE ${program_dir})
        file(GLOB cpp_files "${program_dir}/*.cpp")
        target_sources(${exec_name} PRIVATE ${cpp_files})
        get_filename_component(chapter_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
        set_target_properties(
            ${exec_name}
            PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_OUTPUT_DIRECTORY}/${chapter_name}"
        )
    endif()
endforeach()
