file(GLOB SQL_SRC sql/*.cc)
#file(GLOB STORAGE_SRC storage/*.cpp)

#add_library(mydb_lib ${SQL_SRC} ${STORAGE_SRC})
add_library(apulaz_db_lib ${SQL_SRC})

#add_executable(apulaz_db main.cc)
#target_link_libraries(apulaz_db PRIVATE apulaz_db_lib)