#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>
#include <fstream>
#include <cctype>
#include <algorithm>

void menu() {
  std::cout << "\nPick an option: \n"
            << "  1) Create Todo\n"
            << "  2) Remove Todo\n"
            << "  3) View Todos\n"
            << "  4) Save and Exit\n"
            << ": ";
}

void viewTodos(const std::vector<std::string> &todos) {
  std::cout << "Current Todos:\n";

  if (todos.empty()) {
    std::cout << "No todos available.\n";
    return;
  }

  for (std::size_t i = 0; i < todos.size(); ++i) {
    std::cout << " " << i << ": " << todos[i] << "\n";
  }
}

bool saveTodos(const std::vector<std::string> &todos) {
  std::ofstream out("data/todos.txt");
  if (!out.is_open()) {
    return false;
  }

  for (const auto &todo : todos) {
    out << todo << "\n";
  }

  out.close();
  return !out.fail();
}

bool loadTodos(std::vector<std::string> &todos) {
  std::ifstream in("data/todos.txt");

  if (!in.is_open()) {
    todos.clear();
    std::cout << "Warning: Could not open todos.txt for reading. Starting with an empty todo list.\n";
    return true;
  }

  todos.clear();
  std::string line;
  while (std::getline(in, line)) {
    todos.push_back(line);
  }

  return !in.bad();
}

bool parseInt(const std::string &input, int &value) {
  if (input.empty()) {
    return false;
  }

  std::size_t position = 0;
  try {
    value = std::stoi(input, &position);
  }
  catch (...) {
    return false;
  }

  if (position != input.size()) {
    return false;
  }

  return true;
}

bool parseIndices(const std::string &input, std::vector<int> &indices) {
  indices.clear();

  if (input.empty()) {
    return false;
  }

  std::string number;
  for (std::size_t i = 0; i <= input.size(); ++i) {
    char character = i < input.size() ? input[i] : ' ';

    if (std::isdigit(static_cast<unsigned char>(character)) || character == '-') {
      number.push_back(character);
    } else if (character == ',' || character == ' ' || character == '\t') {
      if (!number.empty()) {
        int index = 0;
        if (!parseInt(number, index)) {
          indices.clear();
          return false;
        }
        indices.push_back(index);
        number.clear();
      }

      if (character == ',' && i + 1 < input.size() && input[i + 1] == ',') {
        indices.clear();
        return false;
      }
    } else {
      indices.clear();
      return false;
    }
  }

  return !indices.empty();
}

bool isBlank(const std::string &text) {
  for (unsigned char character : text) {
    if (!std::isspace(character)) {
      return false;
    }
  }
  return true;
}

int main() {
  system("clear");

  std::cout << ":::::::::::::::::::::\n"
            << "    Todo List\n"
            << ":::::::::::::::::::::\n";

  int choice = 0;
  std::vector<std::string> todos;

  if (!loadTodos(todos)) {
    std::cout << "Error: Could not load todos from file.\n";
  }

  while (choice != 4) {
    menu();

    std::string input;
    if (!std::getline(std::cin, input)) {
      choice = 4;
    } else if (!parseInt(input, choice)) {
      std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
      continue;
    }

    if (choice == 1) {
      system("clear");

      std::string message;
      while (true) {
        std::cout << "Enter your todo message: ";
        if (!std::getline(std::cin, message)) {
          choice = 4;
          break;
        }

        if (isBlank(message)) {
          std::cout << "Error: Todo message cannot be empty. Please enter a valid message.\n";
          continue;
        }

        todos.push_back(message);
        break;
      }
    }
    else if (choice == 2) {
      system("clear");

      if (todos.empty()) {
        std::cout << "No todos to remove yet!\n";
        continue;
      }

      viewTodos(todos);
      std::cout << "\nEnter the indices of the todos to remove (comma-separated, e.g., 0,2,4): ";

      std::string indicesInput;

      if (!std::getline(std::cin, indicesInput)) {
        choice = 4;
      } else {
        std::vector<int> indices;
        if (!parseIndices(indicesInput, indices)) {
          std::cout << "Invalid indices format. Please enter valid indices separated by commas.\n";
        } else {
          bool outOfRange = false;
          for (int index : indices) {
            if (index < 0 || static_cast<std::size_t>(index) >= todos.size()) {
              outOfRange = true;
              break;
            }
          }

          if (outOfRange) {
            std::cout << "Error: One or more indices are out of range. Please enter valid indices.\n";
          } else {
            std::vector<int> uniqueIndices = indices;
            std::sort(uniqueIndices.begin(), uniqueIndices.end());
            uniqueIndices.erase(
                std::unique(uniqueIndices.begin(), uniqueIndices.end()),
                uniqueIndices.end());

            for (int index : uniqueIndices) {
              std::cout << "Removed: \"" << todos[index] << "\"\n";
            }

            for (std::size_t i = uniqueIndices.size(); i > 0; --i) {
              int index = uniqueIndices[i - 1];
              todos.erase(todos.begin() + index);
            }
          }
        }
      }
    }
    else if (choice == 3) {
      system("clear");
      viewTodos(todos);
    }
    else if (choice == 4) {
      std::cout << "Saving todos and exiting the program. Goodbye!\n";
      if (!saveTodos(todos)) {
        std::cout << "Error: Could not save todos to file.\n";
      }
    }
    else {
      std::cout << "Invalid choice. Please select a number between 1 and 4.\n";
    }
  }

  return 0;
}
