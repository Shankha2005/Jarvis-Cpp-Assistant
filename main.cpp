#include <iostream>
#include <string>
#include "Gemini.hpp"

int main() {
    std::string myKey = "PASTE_YOUR_KEY_HERE"; 
    Gemini jarvis(myKey);

    system("clear"); 

    std::cout << "\033[1;32m========================================" << std::endl;
    std::cout << "   JARVIS C++ SYSTEM (Text-In / Voice-Out)" << std::endl;
    std::cout << "========================================\033[0m" << std::endl;

    jarvis.speak("I am online.");

    while(true) {
        std::string input;
        std::cout << "\n\033[1;36mYOU:\033[0m ";
        std::getline(std::cin, input);

        if(input == "exit") break;

        std::string reply = jarvis.ask(input);

        if(reply != "Task Completed.") {
             std::cout << "\033[1;35mJARVIS:\033[0m " << reply << std::endl;
        }
    }
    return 0;
}