#include "ast.hpp"
#include "parser.hpp"

std::string escape(std::string s) {
  size_t b = s.find("_");
  if (b == std::string::npos) {
    return s;
  }
  s.insert(s.begin() + b, '\\');
  return s;
}

std::string Node::to_string() {
  if (is_terminal) {
    return std::format(" {{{} : \"{}\"}} ", escape(TOKEN_TXT[this->construct]),
                       escape(this->value));
  }
  std::string childf;
  for (auto i : this->children) {
    childf.append(i.to_string());
  }
  return std::format("[.{} {}]",
                     escape(NONTERMINAL_TXT[this->construct - TOKEN_LAST]),
                     childf);
}
