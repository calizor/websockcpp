#pragma once
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <set>  // Добавьте этот include
#include <iostream>
#include <memory>  // Для std::shared_ptr, std::weak_ptr

// Добавьте forward declaration если нужно
namespace websocketpp {
template <typename T>
class server;
}

class WebSocketServer {
public:
    WebSocketServer();
    
    void run(uint16_t port);
    void stop();
    void broadcast(const std::string& message);
    
private:
    using server = websocketpp::server<websocketpp::config::asio>;
    using connection_hdl = websocketpp::connection_hdl;
    
    server m_server;
    // Исправленная декларация set
    std::set<connection_hdl, std::owner_less<connection_hdl>> m_connections;
    
    void on_open(connection_hdl hdl);
    void on_close(connection_hdl hdl);
    void on_message(connection_hdl hdl, server::message_ptr msg);
};
