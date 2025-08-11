#include "argparse.hpp"
#include "pfray.hpp"

void
init_args(argparse::ArgumentParser &program) noexcept
{
    program.add_argument("--rows").default_value(50).help(
        "No. of rows in the maze");

    program.add_argument("--cols").default_value(50).help(
        "No. of columns in the maze");

    program.add_argument("--no-diag")
        .flag()
        .help("Disable diagonal traversing");

    program.add_argument("--start")
        .help("Start location")
        .default_value(std::vector<double>{ 0, 0 })
        .nargs(2)
        .scan<'g', double>();

    program.add_argument("--end")
        .help("End location")
        .default_value(std::vector<double>{ 50, 50 })
        .nargs(2)
        .scan<'g', double>();
}

int
main(int argc, char *argv[])
{
    argparse::ArgumentParser program("pfray");
    init_args(program);
    try
    {
        program.parse_args(argc, argv);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what();
    }
    Pfray p(program);
    p.loop();
    return 0;
}
