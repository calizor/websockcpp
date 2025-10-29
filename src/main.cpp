#include "websocket_server.hpp"
#include <iostream>
#include <csignal>
#include <atomic>

std::atomic<bool> running{true};

void signal_handler(int signal) {
    std::cout << "\nПолучен сигнал остановки..." << std::endl;
    running = false;
}

int main() {
    // Установка обработчиков сигналов
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);
    
    try {
        WebSocketServer server;
        
        // Запуск сервера в отдельном потоке
        std::thread server_thread([&server]() {
            server.run(9002);
        });
        
        std::cout << "WebSocket сервер запущен." << std::endl;
        std::cout << "Подключитесь к ws://localhost:9002" << std::endl;
        std::cout << "Нажмите Ctrl+C для остановки..." << std::endl;
        
        // Главный цикл
        while (running) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        std::cout << "Останавливаем сервер..." << std::endl;
        
        // Остановка сервера
        server.stop();
        if (server_thread.joinable()) {
            server_thread.join();
        }
        
        std::cout << "Сервер остановлен." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
