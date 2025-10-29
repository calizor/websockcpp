#include "websocket_server.hpp"
#include <iostream>
#include <thread>
#include <functional>  // Для std::bind

WebSocketServer::WebSocketServer() {
    try {
        // Инициализация сервера
        m_server.init_asio();
        
        // Установка обработчиков с использованием std::bind для ясности
        m_server.set_open_handler(std::bind(&WebSocketServer::on_open, this, std::placeholders::_1));
        m_server.set_close_handler(std::bind(&WebSocketServer::on_close, this, std::placeholders::_1));
        m_server.set_message_handler(std::bind(&WebSocketServer::on_message, this, std::placeholders::_1, std::placeholders::_2));
        
        std::cout << "WebSocket сервер инициализирован" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка инициализации: " << e.what() << std::endl;
        throw;
    }
}

void WebSocketServer::run(uint16_t port) {
    try {
        m_server.listen(port);
        m_server.start_accept();
        std::cout << "Сервер запущен на порту " << port << std::endl;
        m_server.run();
    } catch (const std::exception& e) {
        std::cerr << "Ошибка запуска сервера: " << e.what() << std::endl;
    }
}

void WebSocketServer::stop() {
    m_server.stop_listening();
    // Аккуратно закрываем все соединения
    for (auto it = m_connections.begin(); it != m_connections.end(); ) {
        try {
            m_server.close(*it, websocketpp::close::status::going_away, "Сервер останавливается");
            it = m_connections.erase(it);
        } catch (...) {
            ++it;
        }
    }
}

void WebSocketServer::broadcast(const std::string& message) {
    for (auto& hdl : m_connections) {
        try {
            m_server.send(hdl, message, websocketpp::frame::opcode::text);
        } catch (...) {
            // Игнорируем ошибки отправки
        }
    }
}

void WebSocketServer::on_open(connection_hdl hdl) {
    m_connections.insert(hdl);
    std::cout << "Новое подключение. Всего подключений: " 
              << m_connections.size() << std::endl;
}

void WebSocketServer::on_close(connection_hdl hdl) {
    m_connections.erase(hdl);
    std::cout << "Подключение закрыто. Осталось подключений: " 
              << m_connections.size() << std::endl;
}

void WebSocketServer::on_message(connection_hdl hdl, server::message_ptr msg) {
    std::string payload = msg->get_payload();
    std::cout << "Получено сообщение: " << payload << std::endl;
    
    // Эхо-ответ
    try {
        m_server.send(hdl, "Эхо: " + payload, websocketpp::frame::opcode::text);
    } catch (const websocketpp::exception& e) {
        std::cerr << "Ошибка отправки: " << e.what() << std::endl;
    }
}
