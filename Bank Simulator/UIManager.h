#ifndef UIMANAGER_H
#define UIMANAGER_H

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <windows.h>

class UIManager {
public:
  // Basic ANSI Colors
  static const std::string RESET;
  static const std::string RED;
  static const std::string GREEN;
  static const std::string YELLOW;
  static const std::string BLUE;
  static const std::string MAGENTA;
  static const std::string CYAN;
  static const std::string WHITE;
  static const std::string BOLD;

  static void clearScreen() { std::cout << "\033[2J\033[H"; }

  static void printHeader(const std::string &title) {
    clearScreen();
    std::cout << BOLD << CYAN
              << "=========================================================="
              << RESET << std::endl;
    std::cout << BOLD << WHITE << "              " << title << RESET
              << std::endl;
    std::cout << BOLD << CYAN
              << "=========================================================="
              << RESET << std::endl;
    std::cout << std::endl;
  }

  static void loadingAnimation(const std::string &message) {
    std::cout << WHITE << message;
    for (int i = 0; i < 3; ++i) {
      std::cout << "." << std::flush;
      std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
    std::cout << RESET << std::endl;
  }

  static void playSound(bool success) {
    if (success) {
      Beep(750, 200);
      Beep(1000, 200);
    } else {
      Beep(250, 400);
    }
  }

  static void printDashboard(double balance, double deposits,
                             double withdrawals, int transCount) {
    std::cout << BOLD << YELLOW << "  [ DASHBOARD ]" << RESET << std::endl;
    std::cout << "  +-----------------------+-----------------------+"
              << std::endl;
    std::cout << "  | BALANCE: " << GREEN << std::fixed << std::setprecision(2)
              << std::setw(12) << balance << RESET << " | DEPOSITS: " << GREEN
              << std::setw(11) << deposits << RESET << " |" << std::endl;
    std::cout << "  +-----------------------+-----------------------+"
              << std::endl;
    std::cout << "  | WITHDRAWALS: " << RED << std::setw(8) << withdrawals
              << RESET << " | TRANSACTIONS: " << BLUE << std::setw(7)
              << transCount << RESET << " |" << std::endl;
    std::cout << "  +-----------------------+-----------------------+"
              << std::endl
              << std::endl;
  }

  static void drawGraph(const std::vector<double> &history) {
    if (history.empty())
      return;

    double maxVal = *std::max_element(history.begin(), history.end());
    double minVal = *std::min_element(history.begin(), history.end());
    if (maxVal == minVal)
      maxVal += 1.0;

    std::cout << BOLD << MAGENTA << "  [ BALANCE TREND ]" << RESET << std::endl;
    int height = 10;
    for (int h = height; h >= 0; --h) {
      double currentLevel = minVal + (maxVal - minVal) * h / height;
      std::cout << "  " << std::setw(8) << std::fixed << std::setprecision(0)
                << currentLevel << " | ";
      for (double val : history) {
        if (val >= currentLevel) {
          std::cout << GREEN << "##" << RESET;
        } else {
          std::cout << "  ";
        }
      }
      std::cout << std::endl;
    }
    std::cout << "           +";
    for (size_t i = 0; i < history.size(); ++i)
      std::cout << "--";
    std::cout << std::endl << std::endl;
  }

  static void pause() {
    std::cout << std::endl << WHITE << "Press Enter to continue..." << RESET;
    std::cin.ignore(1000, '\n');
    std::cin.get();
  }
};

const std::string UIManager::RESET = "\033[0m";
const std::string UIManager::RED = "\033[31m";
const std::string UIManager::GREEN = "\033[32m";
const std::string UIManager::YELLOW = "\033[33m";
const std::string UIManager::BLUE = "\033[34m";
const std::string UIManager::MAGENTA = "\033[35m";
const std::string UIManager::CYAN = "\033[36m";
const std::string UIManager::WHITE = "\033[37m";
const std::string UIManager::BOLD = "\033[1m";

#endif // UIMANAGER_H
