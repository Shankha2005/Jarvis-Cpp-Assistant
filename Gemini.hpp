#ifndef GEMINI_HPP
#define GEMINI_HPP

#include <iostream>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <cstdlib> 
#include "json.hpp"

using json = nlohmann::json;

size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* s) {
    size_t newLength = size * nmemb;
    try {
        s->append((char*)contents, newLength);
    } catch(std::bad_alloc &e) {
        return 0;
    }
    return newLength;
}

class Gemini {
private:
    std::string apiKey;
    std::string url;
    json chatHistory; 

public:
    Gemini(std::string key) {
        apiKey = "PASTE_YOUR_KEY_HERE";
        url = "https://generativelanguage.googleapis.com/v1beta/models/gemini-2.5-flash:generateContent?key=" + apiKey;
        chatHistory = json::array();
        
        json systemInst;
        systemInst["role"] = "user";
        systemInst["parts"][0]["text"] = 
            "You are an AI System Assistant. "
            "RULES: "
            "1. If user asks for a command, start reply with 'CMD:'. "
            "2. Keep spoken responses short.";
        chatHistory.push_back(systemInst);
        
        json modelAck;
        modelAck["role"] = "model";
        modelAck["parts"][0]["text"] = "System systems online.";
        chatHistory.push_back(modelAck);
    }

    void speak(std::string text) {
        std::string safeText = "";
        for(char c : text) {
            if(c == '"') continue; 
            safeText += c;
        }

        std::string command = "powershell.exe -Command \"Add-Type -AssemblyName System.Speech; (New-Object System.Speech.Synthesis.SpeechSynthesizer).Speak('" + safeText + "')\" > /dev/null 2>&1 &";
        
        system(command.c_str());
    }

    std::string ask(std::string userMessage) {
        json userEntry;
        userEntry["role"] = "user";
        userEntry["parts"][0]["text"] = userMessage;
        chatHistory.push_back(userEntry);

        json payload;
        payload["contents"] = chatHistory;
        std::string jsonString = payload.dump();

        CURL* curl;
        CURLcode res;
        std::string responseBuffer;

        curl = curl_easy_init();
        if(curl) {
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            struct curl_slist* headers = NULL;
            headers = curl_slist_append(headers, "Content-Type: application/json");
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonString.c_str());
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseBuffer);
            res = curl_easy_perform(curl);
            curl_easy_cleanup(curl);
            curl_slist_free_all(headers);
        }

        try {
            auto jsonResponse = json::parse(responseBuffer);
            std::string aiAnswer = jsonResponse["candidates"][0]["content"]["parts"][0]["text"];

            if (aiAnswer.rfind("CMD:", 0) == 0) {
                std::string command = aiAnswer.substr(5);
                speak("Executing command.");
                std::cout << "\033[1;33m[SYSTEM] Executing: " << command << "\033[0m" << std::endl;
                system(command.c_str());
                
                json aiEntry;
                aiEntry["role"] = "model";
                aiEntry["parts"][0]["text"] = "Executed: " + command;
                chatHistory.push_back(aiEntry);
                return "Task Completed.";
            } 
            else {
                json aiEntry;
                aiEntry["role"] = "model";
                aiEntry["parts"][0]["text"] = aiAnswer;
                chatHistory.push_back(aiEntry);
                speak(aiAnswer);
                
                return aiAnswer;
            }

        } catch (json::exception& e) {
            return "GOOGLE ERROR: " + responseBuffer;
        }
    }
};

#endif