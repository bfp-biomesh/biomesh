#include <biomesh.hpp>
#include <iostream>

using namespace biomesh;

int
main(int argc, char **argv)
{
    vector_field vf (argv[1], argv[2]);
    vf.load_vtk_grid();
    vf.preprocess();

    fiber_grid<fiber3D, vertex3D> grid (argv[3]);
    grid.generate_fiber_grid(vf);

    if (grid.size() == 0)
    {
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < grid.size(); ++i)
    {
        auto fiber = grid[i];

        // skip fibers that are leaving the box
        double dx = fiber[0]('x') - 1.5;
        double dy = fiber[0]('y') - 1.5;
        if (dx * dx + dy * dy > 1.5 * 1.5)
        {
            continue;
        }

        double begin = fiber[0]('z');
        double end = fiber[fiber.size() - 1]('z');
        
        // Every fiber greater than 11 (box is 12) seems 
        // to be a good upper bound aswell as 1 as lower bound. 
        // Otherwise the check also fails when a fiber starts just slightly above the floor
        if (begin > 1.0 or end < 11.0)
        {
            std::cerr << "Fiber " << i << " is incomplete: z from " << begin << " to " << end << "\n";
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}