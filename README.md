# Jarvis C++ System Assistant

A voice-activated Linux terminal assistant built in C++ that uses the Google Gemini API to execute system commands and speak responses.

## Key Features
* **System Control:** Executes Linux shell commands (e.g., `mkdir`, `ls`) directly from chat.
* **Voice Output:** Uses Windows PowerShell's speech engine (via WSL) for high-quality audio.
* **Memory:** Context-aware conversation history.
* **Core Engineering:** Built from scratch using `LibCurl` for networking and `nlohmann/json` for parsing.

## Tech Stack
* **Language:** C++
* **API:** Google Gemini 1.5 Flash
* **Libraries:** LibCurl, Nlohmann JSON

## How to Run

1.  **Install Dependencies:**
    ```bash
    sudo apt-get install libcurl4-openssl-dev
    ```

2.  **Clone & Configure:**
    * Clone this repository.
    * Open `main.cpp` and replace `"PASTE_YOUR_API_KEY_HERE"` with your actual Gemini API Key.

3.  **Compile:**
    ```bash
    g++ main.cpp -o jarvis -lcurl
    ```

4.  **Run:**
    ```bash
    ./jarvis
    ```

## 📝 License
Open source under the MIT License.