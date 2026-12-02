#include <biomesh.hpp>
#include <filesystem>

using namespace biomesh;
using fiber_grid3d = fiber_grid<fiber3D, vertex3D>;

int
usage() {
    std::cerr << "Usage: biomesh run <config.xml>";
    return EXIT_FAILURE;    
}

int
main (int argc, char **argv)
{
    if (argc != 3 || std::string (argv[1]) != "run")
        return usage();

    const std::filesystem::path config_path(argv[2]);
    configuration config(config_path.string());
    config.read_config_file();

    const std::filesystem::path vtk_path = config_path.parent_path() / config.get_value<std::string> ("vector_field_path");
    if (!std::filesystem::exists(vtk_path)) {
        throw std::runtime_error("VTK file not found: " + vtk_path.string());
    }

    vector_field field(vtk_path, config.get_value<std::string>("vector_field_tag"));
    field.load_vtk_grid();
    field.preprocess();

    fiber_grid3d fiber_grid(config_path.string());
    if (fiber_grid.generate_fiber_grid(field) != BIOMESH_SUCCESS) {
        std::cerr << "Fiber generation failed";
        return EXIT_FAILURE;
    }

    const std::string output = config_path.stem().string();
    json_parser jp;
    jp.export_fiber_grid_json<fiber_grid3d> (fiber_grid, output + ".json");

    visualization::export_fiber_grid_vtk<fiber_grid3d> (fiber_grid, output);
}