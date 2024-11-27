#include "ast.hpp"
#include "parser.hpp"

std::string escape(std::string s) {
  for (size_t b = s.find("_"); b != std::string::npos;
       b = s.find("_")) { // std::string::npos is the return value of find when
                          // it does not find anything.
    s.insert(s.begin() + b, '\\');
  }
  return s;
}

std::string Node::to_string() {
  if (is_terminal) {
    return std::format(" {} ", escape(TOKEN_TXT[this->construct]));
  }
  std::string childf;
  for (auto i : this->children) {
    childf.append(i.to_string());
  }
  return std::format("[.{} {}]",
                     escape(NONTERMINAL_TXT[this->construct - TOKEN_LAST]),
                     childf);
}
