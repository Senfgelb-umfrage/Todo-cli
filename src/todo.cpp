#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <limits>
#include <fstream>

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
    std::cout << "No todos available.\n"; // Inform the user if there are no todos
    return;
  }

  for (int i = 0; i < static_cast<int>(todos.size()); ++i) {
    std::cout << " " << i << ": " << todos[i] << "\n"; // Display each todo with its index
  }
}

bool saveTodos(const std::vector<std::string> &todos) {
  std::ofstream out("data/todos.txt");
  if (!out.is_open()) {
    return false;
  }

  for (const auto &todo : todos) {
    out << todo << "\n"; // Write each todo to the file
  }
  return true;
}

bool loadTodos(std::vector<std::string> &todos) {
  std::ifstream in("data/todos.txt");

  if (!in) {
    std::cout << "Warning: Could not open todos.txt for reading. Starting with an empty todo list.\n";
    return true; // Return true to allow the program to continue with an empty list
  }

  if (!in.is_open()) {
    return false;
  }

  todos.clear();
  std::string line;
  while (std::getline(in, line)) {
    todos.push_back(line);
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

    if (!(std::cin >> choice)) {
      std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
      std::cin.clear(); // Clear the error flag
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
      continue;
    }

    if (choice == 1) {
      system("clear");

      std::string message;
      
      while (message.empty()) {
        std::cout << "Enter your todo message: ";
        std::cin.ignore(); // Clear the newline character from the input buffer
        std::getline(std::cin, message); // Read the entire line for the todo message

        if (message.empty()) {
          std::cout << "Error: Todo message cannot be empty. Please enter a valid message.\n";
        }
      }

      todos.push_back(message); // Add the new todo to the list
    } 
    else if (choice == 2) {
      system("clear");
     
      if (todos.empty()) {
        std::cout << "No todos to remove yet!\n";
        continue;
      }

      viewTodos(todos); 
      std::cout << "\nEnter the index of the todo to remove (0 to " << todos.size() - 1 << "): ";

      size_t index = 0;
      if (!(std::cin >> index)) {
        std::cout << "Invalid index format.\n";

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        continue;
      }

      if (index < todos.size()) {
        std::cout << "Removed: \"" << todos[index] << "\"\n"; 
        todos.erase(todos.begin() + index); 
      }
      else {
        std::cout << "Error: Index out of range. Please enter a valid index.\n";
      }
    }
    else if (choice == 3) {
      system("clear");
      viewTodos(todos); // Call the function to view current todos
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
}
