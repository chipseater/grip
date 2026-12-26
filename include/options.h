struct Options {
  bool case_sensitive;
  bool count;
  bool inversed;
  bool line_nb;
  bool offset;
  bool version;
};

// Set the default options there
struct Options options = {
  .case_sensitive = true,
  .count = false,
  .inversed = false,
  .line_nb = false,
  .offset = false,
  .version = false
};

void fetch_options(int argc, char* argv[]) {
  int opt;
  while ((opt = getopt(argc, argv, "ivcnbV")) != -1) {
    switch ((char)opt) {
      case 'i': options.case_sensitive = false; break;
      case 'c': options.count = true; break;
      case 'v': options.inversed = true; break;
      case 'n': options.line_nb = true; break;
      case 'b': options.offset = true; break;
      case 'V': options.version = true; break;
    }
  }
}
