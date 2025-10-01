file(GLOB TESTS *.cc)

foreach(testfile ${TESTS})
    get_filename_component(testname ${testfile} NAME_WE)
    add_executable(${testname} ${testfile})
    target_link_libraries(${testname} PRIVATE apulaz_db_lib)
    add_test(NAME ${testname} COMMAND ${testname})
endforeach()
