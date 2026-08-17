
# add_executable(program_0201)
# target_sources(
#     program_0201
#     PRIVATE
#     program_02.01/program_02.01.cpp
# )

# add_executable(program_0202)
# target_sources(
#     program_0202
#     PRIVATE
#     program_02.02/program_02.02.cpp
# )

# get current directory of cmakelists.txt all file or dir path
file(
    GLOB program_dirs
    LIST_DIRECTORIES true
    "${CMAKE_CURRENT_SOURCE_DIR}/*"
)

foreach(program_dir ${program_dirs})
    if(IS_DIRECTORY ${program_dir})
        get_filename_component(exec_name ${program_dir} NAME)
        file(GLOB cpp_files "${program_dir}/*.cpp")
        add_executable(${exec_name} ${cpp_files})
        get_filename_component(chapter_name ${CMAKE_CURRENT_SOURCE_DIR} NAME)
        set_target_properties(
            ${exec_name}
            PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${EXECUTABLE_OUTPUT_DIRECTORY}/${chapter_name}"
        )
    endif()
endforeach()
        