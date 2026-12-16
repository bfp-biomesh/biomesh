#pragma once
#include <cstdlib>
#include <iostream>
#include <biomesh_version.hpp>
#include <getopt.h>
#include <unistd.h>

// POSIX option:
// https://pubs.opengroup.org/onlinepubs/9699919799/functions/getopt.html
static struct option const BIOMESH_OPTIONS[] = { 
  { "help", no_argument, NULL, 'h' },
  { "version", no_argument, NULL, 'v' },
  { "config", required_argument, NULL, 'c' },
  { NULL, 0, NULL, 0 }
};

// Same order as BIOMESH_OPTIONS.
static char const *const BIOMESH_HELP[] {"Help for Biomesh", "Print version",
                                         "Provide config file" };

int usage(int status);
char const* parse_short_opts (struct option const options[]);
char const* command_line_parser (int argc, char **argv);