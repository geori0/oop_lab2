#include "Seven.h"

#include <iostream>
#include <string>

int main() {
  std::cout << "Введи два числа через enter для подсчета суммы и разности" << std::endl;
  std::string x_s, y_s;

  std::cin >> x_s;
  std::cin >> y_s;

  Seven x{x_s};
  Seven y{y_s};

  Seven add{x.add(y)};
  Seven sub{x.sub(y)};

  std::cout << "Cумма: ";
  add.print(std::cout) << std::endl;
  
  std::cout << "Разность: ";
  sub.print(std::cout) << std::endl;
  return 0;
}