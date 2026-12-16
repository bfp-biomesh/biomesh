#include "cli_parser.h"

int
usage (int status)
{
  std::ostream &out = status == EXIT_SUCCESS ? std::cout : std::cerr;
  out << "Usage: biomesh [-hv] -c <config.xml>\n";
  for (size_t i = 0; BIOMESH_OPTIONS[i].name != NULL; ++i)
    {
      out << "  -" << (char)BIOMESH_OPTIONS[i].val << ", --"
          << BIOMESH_OPTIONS[i].name << '\t' << BIOMESH_HELP[i] << '\n';
    }
  return status;
}

char const *
parse_short_opts (struct option const options[])
{
  size_t len = 1;

  for (struct option const *opt = options; opt->name != NULL; ++opt)
    {
      len += 1 + (unsigned)opt->has_arg;
    }

  char *const short_string = (char *const)malloc (len + 1);
  char *short_ptr = short_string;

  *short_ptr++ = ':';
  for (struct option const *opt = options; opt->name != NULL; ++opt)
    {
      *short_ptr++ = (char)opt->val;
      switch (opt->has_arg)
        {
        case optional_argument:
          *short_ptr++ = ':';
          [[fallthrough]];
        case required_argument:
          *short_ptr++ = ':';
        }
    }
  *short_ptr++ = '\0';

  return short_string;
}

char const*
command_line_parser (int argc, char **argv)
{
  char const *config_file = NULL;
  char const *const short_opts = parse_short_opts (BIOMESH_OPTIONS);

  int c;
  while ((c = getopt_long (argc, argv, short_opts, BIOMESH_OPTIONS, NULL)) != -1)
    {
      switch (c)
        {
        case 'h':
          std::exit (usage (EXIT_SUCCESS));
        case 'v':
          std::cout << "Biomesh version: v" << BIOMESH_VERSION << '\n';
          std::exit (EXIT_SUCCESS);
        case 'c':
          config_file = optarg;
          break;
        case ':':
          std::cerr << "biomesh: option requires an argument: -" << (char)optopt << '\n';
          std::exit (usage (EXIT_FAILURE));
        default:
          // optopt is 0 for an unknown long option.
          if (optopt != 0)
            std::cerr << "biomesh: invalid option: -" << (char)optopt << '\n';
          else
            std::cerr << "biomesh: invalid option: " << argv[optind - 1]
                      << '\n';
          std::exit (usage (EXIT_FAILURE));
        }
    }

  if (config_file == NULL || optind != argc)
    std::exit (usage (EXIT_FAILURE));

  free ((void*) short_opts);

  return config_file;
}