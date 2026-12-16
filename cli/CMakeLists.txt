include(GNUInstallDirs)

add_executable(biomesh_cli biomesh_cli.cpp cli_parser.cpp)
target_link_libraries(biomesh_cli PRIVATE BIOMESH::biomesh)
set_target_properties(biomesh_cli PROPERTIES OUTPUT_NAME biomesh)

install(TARGETS biomesh_cli RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
