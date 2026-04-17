#include <iostream>

#include <cmdr.h>
#include <mfile.h>

#include "token.h"

int main(int argc, const char **argv) {
  cmdr::cmdr args;
  cmdr::option_id file_opt =
      args.option("file").position(0).help("read file").required().finalize();

  cmdr::option_id tokenize_opt = args.option("tokenize")
                                     .abbrev('t')
                                     .full("tokenize")
                                     .help("tokenize file")
                                     .finalize();

  cmdr::options set = args.parse(argc, argv);

  const char *filename = set.get<const char *>(file_opt);

  mfile file{filename};

  arcana_tokens_t *tokens = arcana_tokens_init(
      {
          .content = {},
          .tokenizer = monkey_tokenizer,
      },
      nullptr);

  (void)tokens;
  if (set.get<bool>(tokenize_opt)) {
    return 0;
  }

  std::cout << (std::string_view)file << std::endl;
}
