#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>
#include <fstream>
#include <cctype>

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
      std::cout << "\nEnter the index of the todo to remove (0 to " << todos.size() - 1 << "): ";

      std::string indexInput;
      if (!std::getline(std::cin, indexInput)) {
        choice = 4;
      } else {
        int index = 0;
        if (!parseInt(indexInput, index)) {
          std::cout << "Invalid index format.\n";
        } else if (index < 0 || static_cast<std::size_t>(index) >= todos.size()) {
          std::cout << "Error: Index out of range. Please enter a valid index.\n";
        } else {
          std::cout << "Removed: \"" << todos[index] << "\"\n";
          todos.erase(todos.begin() + index);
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
