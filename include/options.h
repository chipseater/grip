struct Options {
  bool case_sensitive;
  bool count;
  bool inversed;
  bool version;
};

// Set the default options there
struct Options options = {
  .case_sensitive = true,
  .count = false,
  .inversed = false,
  .version = false
};

void fetch_options(int argc, char* argv[]) {
  int opt;
  while ((opt = getopt(argc, argv, "ivcV")) != -1) {
    switch ((char)opt) {
      case 'i': options.case_sensitive = false; break;
      case 'c': options.count = true; break;
      case 'v': options.inversed = true; break;
      case 'V': options.version = true; break;
    }
  }
}
