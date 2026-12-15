struct Options {
  bool case_sensitive;
  bool count;
};

struct Options options;

void fetch_options(int argc, char* argv[]) {
  int opt = getopt(argc, argv, optstring);
  while (opt != -1) {
    switch ((char)opt) {
      case 'i': options.case_sensitive = false; break;
      case 'c': options.count = true; break;
    }
    opt = getopt(argc, argv, optstring);
  }
}
