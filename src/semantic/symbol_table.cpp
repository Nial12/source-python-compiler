#include "symbol_table.hpp"
#include "../exegen/codegen.hpp"
#include "../lexer/token.hpp"
#include "../parser/parser.hpp"
#include <cstddef>
#include <cstdio>
#include <optional>
#include <print>
#include <string>
#include <unordered_map>
#include <vector>

int ID = 0;

std::string Symbol::to_string() {
  if (this->type != FUNCTION_T) {
    return std::string(TYPE_TXT[this->type]);
  } else {
    std::string str = std::string(TYPE_TXT[this->type]) + "(";
    for (Type t : this->subtypes) {
      str = str + std::string(TYPE_TXT[t]) + ", ";
    }
    // str.erase(str.size() - 1);
    // str[str.size()] = ')';
    if (subtypes.size() != 0) {
      str.erase(str.size() - 1);
      str.erase(str.size() - 1);
    }
    str.push_back(')');
    str.push_back('\0');

    return str;
  }
}

// Symbol::Symbol(Type type, std::vector<Type> subtypes, Position p, int id,
//                bool is_stack, size_t replacement_index, size_t stack_offset)
//                {
//   this->type = type;
//   this->subtypes = subtypes;
//   this->p = p;
//   this->id = id;
//   this->is_stack = is_stack;
//   this->replacement_index = replacement_index;
//   this->stack_offset = stack_offset;
// }
//
// Symbol::Symbol(Type type, std::vector<Type> subtypes, Position p) {
//   this->type = type;
//   this->subtypes = subtypes;
//   this->p = p;
//   this->id = ID++;
// }
//
// Symbol::Symbol(Type type, std::vector<Type> subtypes) {
//   this->type = type;
//   this->subtypes = subtypes;
//   this->id = ID++;
// }
//
// Symbol::Symbol() {}

bool SymbolTable::contains(std::string name, std::vector<SymbolTable> *tables) {
  if (this->symbols.contains(name)) {
    return true;
  } else {
    if (this->parent == -1) {
      return false;
    } else {
      return (*tables)[this->parent].contains(name, tables);
    }
  }
}

bool SymbolTable::contains(std::string name) {
  if (this->symbols.contains(name)) {
    return true;
  } else {
    if (this->parent == -1) {
      return false;
    } else {
      return (*tables)[this->parent].contains(name, tables);
    }
  }
}

bool SymbolTable::assign_contains(std::string name,
                                  std::vector<SymbolTable> *tables,
                                  Position p) {
  if (!this->contains(name, tables)) {
    return false;
  } else {
    Symbol s = this->get(name, tables).value();
    if (s.p > p) {
      s.p = p;
      this->replace(name, tables, s);
    }
    return true;
  }
}

bool SymbolTable::assign_contains(std::string name, Position p) {
  if (!this->contains(name, tables)) {
    return false;
  } else {
    Symbol s = this->get(name, tables).value();
    if (s.p > p) {
      s.p = p;
      this->replace(name, tables, s);
    }
    return true;
  }
}

void SymbolTable::replace(std::string name, std::vector<SymbolTable> *tables,
                          Symbol s) {
  if (this->symbols.contains(name)) {
    this->symbols[name] = s;
  } else {
    (*tables)[this->parent].replace(name, tables, s);
  }
}

void SymbolTable::replace(std::string name, Symbol s) {
  if (this->symbols.contains(name)) {
    this->symbols[name] = s;
  } else {
    (*tables)[this->parent].replace(name, tables, s);
  }
}

std::string SymbolTable::to_string() {
  std::string str = "Number = ";
  str = str + std::to_string(this->number) + "\n";
  str = str + "Function = " + this->function + "\n";
  str = str + "Parent = " + std::to_string(this->parent) + "\n";
  unsigned long maxl = 0;
  for (auto kv : this->symbols) {
    maxl = (kv.first.size() > maxl) ? kv.first.size() : maxl;
  }
  for (auto kv : this->symbols) {
    std::string padding = "";
    for (unsigned long i = 0; i < maxl - kv.first.size(); i++)
      padding.push_back(' ');
    str = str + kv.first + padding + " | " + kv.second.to_string() + "\n";
  }

  return str;
}

SymbolTable::SymbolTable(int number, int parent, std::string function,
                         std::unordered_map<std::string, Symbol> symbols,
                         std::vector<SymbolTable> *tables) {
  this->number = number;
  this->parent = parent;
  this->symbols = symbols;
  this->function = function;
  this->tables = tables;
}

void SymbolTable::insert(std::string s) {
  std::vector<Type> subtypes = std::vector<Type>();
  this->insert(s, Symbol(UNKNOWN_T, subtypes, Position(-1, -1), ID++));
}

void SymbolTable::insert(Node *n) {
  std::vector<Type> subtypes = std::vector<Type>();
  this->insert(n->value, Symbol(UNKNOWN_T, subtypes, n->position, ID++));
}

void SymbolTable::insert(std::string s, Symbol sy) {
  this->symbols.try_emplace(s, sy);
}

std::optional<Symbol> SymbolTable::get(std::string s,
                                       std::vector<SymbolTable> *tables) {
  if (this->symbols.contains(s)) {
    return symbols[s];
  } else {
    if (this->parent == -1) {
      return {};
    } else {
      return (*tables)[this->parent].get(s, tables);
    }
  }
}

std::optional<Symbol> SymbolTable::get(std::string s) {
  if (this->symbols.contains(s)) {
    return symbols[s];
  } else {
    if (this->parent == -1) {
      return {};
    } else {
      return (*tables)[this->parent].get(s, tables);
    }
  }
}

Symbol SymbolTable::operator[](std::string s) {
  if (this->symbols.contains(s)) {
    return symbols[s];
  } else {
    return (*tables)[this->parent][s];
  }
}

void generate_symbol_table_aux_fun(Node *child, int number,
                                   std::string function, int *table_count,
                                   std::vector<SymbolTable> *tables,
                                   bool *no_error) {
  (*table_count)++;
  (*tables).insert(tables->begin() + *table_count,
                   SymbolTable(*table_count, number, function,
                               std::unordered_map<std::string, Symbol>(),
                               tables));
  SymbolTable *t = &(*tables)[number];

  std::vector<Type> v;
  for (unsigned int i = 0; i < child->children.size() - 2; i++) {
    // This is where you are supposed to put the the types of the function's
    // arguments
    v.push_back(UNKNOWN_T);
  }
  t->symbols[child->children[0].value] =
      Symbol(FUNCTION_T, v, child->children[0].position, ID++);
  (*t)[child->children[0].value].set_replacement_index(STATIC_KEYS++);

  generate_symbol_table_aux(child, table_count, tables, no_error);
}

void generate_symbol_table_aux(Node *ast, int *table_count,
                               std::vector<SymbolTable> *tables,
                               bool *no_error) {
  int number = *table_count;
  SymbolTable *table = &(*tables)[number];

  if (ast->construct == FUNBLOCK) {
    for (unsigned int i = 1; i < ast->children.size() - 1; i++) {
      std::string name = ast->children[i].value;
      if (name != "len" && name != "list" && name != "range") {
        if (!table->contains(ast->children[i].value, tables)) {
          table->insert(&ast->children[i]);
        } else {
          std::print("\x1b[38:5:9mERROR\x1b[0m : Function parameter {} {} "
                     "shadows {} {}\n",
                     ast->children[i].value,
                     ast->children[i].position.to_string(),
                     ast->children[i].value,
                     table->get(ast->children[i].value, tables)->p.to_string());
          *no_error = false;
          // Warning the function's parameter shadows a variable
        }
      } else {
        std::print("\x1b[38:5:9mERROR\x1b[0m : Function parameter {} {} "
                   "shadows the built in function {}\n",
                   name, ast->children[i].position.to_string(), name);

        *no_error = false;
      }
    }
  }
  std::vector<Node *> unk_stack;
  std::vector<Node *> node_stack;
  std::vector<Node *> fun_stack;
  std::vector<std::string> fun_name_stack;
  Node *curr = ast;
  while (curr != NULL) {
    for (unsigned int i = 0; i < curr->children.size(); i++) {
      Node *child = &curr->children[i];
      switch (child->construct) {
      case FORBLOCK:
      case ASSIGN: {
        std::string name = child->children[0].value;
        if (name != "len" && name != "list" && name != "range") {
          if (child->children[0].construct == IDENT) {
            if (!table->assign_contains(child->children[0].value, tables,
                                        child->children[0].position)) {
              table->insert(&child->children[0]);
            }
          }
        } else {
          std::print("\x1b[38:5:9mERROR\x1b[0m : Variable {} {} "
                     "shadows the built in function {}\n",
                     name, child->children[0].position.to_string(), name);

          *no_error = false;
        }
        node_stack.push_back(child);
      } break;
      case FUNBLOCK: {
        fun_stack.push_back(child);
        std::string name = child->children[0].value;
        fun_name_stack.push_back(name);
        if (name != "len" && name != "list" && name != "range") {
          if (!table->contains(name, tables)) {
            table->insert(&child->children[0]);
          } else {
            std::print("\x1b[38:5:9mERROR\x1b[0m : Function {} {} "
                       "shadows {} {}\n",
                       name, child->children[0].position.to_string(), name,
                       table->get(name, tables)->p.to_string());
            *no_error = false;

            // Warning the function's name shadows a variable
          }
        } else {
          std::print("\x1b[38:5:9mERROR\x1b[0m : Function {} {} "
                     "shadows the built in function {}\n",
                     name, child->children[0].position.to_string(), name);

          *no_error = false;
        }
      } break;

      case IDENT: {
        std::string name = child->value;
        if (name != "len" && name != "list" && name != "range") {
          if (!table->contains(name, tables)) {
            unk_stack.push_back(child);
          }
        }
      }

      default: {
        node_stack.push_back(child);
      } break;
      }
    }

    if (node_stack.size()) {
      curr = node_stack[node_stack.size() - 1];
      node_stack.pop_back();
    } else {
      curr = NULL;
    }
  }

  // This part initializes the symbol table for the function that were
  // declared in this scope

  Node *unk_id = unk_stack[0];
  for (unsigned int i = 0; i < unk_stack.size(); unk_id = unk_stack[++i]) {
    if (!table->contains(unk_id->value, tables)) {
      std::print("\x1b[38:5:9mERROR 1\x1b[0m : Undefined identifier {} {}\n",
                 unk_id->value, unk_id->position.to_string());
      *no_error = false;
    } else {
      Symbol id = table->get(unk_id->value, tables).value();
      if (id.p > unk_id->position) {
        if (id.type != FUNCTION_T) {
          std::print(
              "\x1b[38:5:9mERROR 2\x1b[0m : Undefined identifier {} {}\n",
              unk_id->value, unk_id->position.to_string());
          *no_error = false;
        }
      }
    }
  }

  Node *child = fun_stack[0];
  for (unsigned int i = 0; i < fun_stack.size(); child = fun_stack[++i]) {
    generate_symbol_table_aux_fun(child, number, fun_name_stack[i], table_count,
                                  tables, no_error);
  }
}

std::vector<SymbolTable> generate_symbol_table(Node *ast, bool *no_error) {
  int table_count = 0;
  std::vector<SymbolTable> tables = std::vector<SymbolTable>();
  tables.push_back(SymbolTable(
      0, -1, "@main", std::unordered_map<std::string, Symbol>(), &tables));
  generate_symbol_table_aux(ast, &table_count, &tables, no_error);
  return tables;
}

std::string symbol_table_vec_to_string(std::vector<SymbolTable> tables) {
  unsigned int i = 0;
  std::string str = std::string();
  for (; i < tables.size() - 1; i++) {
    str = str + tables[i].to_string() +
          "\n"
          "--------------------------------------------------------------------"
          "-------------" +
          "\n\n";
  }

  str = str + tables[i].to_string();

  return str;
}

int get_table_index_from_parent_and_name(std::vector<SymbolTable> *tables,
                                         unsigned int parent,
                                         std::string name) {
  for (unsigned int i = parent + 1; i < tables->size(); i++) {
    if ((*tables)[i].parent == (int)parent && (*tables)[i].function == name) {
      return i;
    }
  }

  return -1;
}
