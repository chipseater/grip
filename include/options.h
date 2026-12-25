struct Options {
  bool case_sensitive;
  bool count;
  bool inversed;
  bool line_nb;
  bool version;
};

// Set the default options there
struct Options options = {
  .case_sensitive = true,
  .count = false,
  .inversed = false,
  .line_nb = false,
  .version = false
};

void fetch_options(int argc, char* argv[]) {
  int opt;
  while ((opt = getopt(argc, argv, "ivcnV")) != -1) {
    switch ((char)opt) {
      case 'i': options.case_sensitive = false; break;
      case 'c': options.count = true; break;
      case 'v': options.inversed = true; break;
      case 'n': options.line_nb = true; break;
      case 'V': options.version = true; break;
    }
  }
}
