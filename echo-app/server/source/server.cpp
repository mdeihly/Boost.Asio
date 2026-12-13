
#include "config.h"
#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <string>

using boost::asio::ip::tcp;
using boost::system::error_code;

// One Session per connected client.
class Session : public std::enable_shared_from_this<Session> {
  public:
    explicit Session(tcp::socket socket) : socket_(std::move(socket)) {}

    void start() {
        std::cout << "[SESSION] Starting session for client: " << socket_.remote_endpoint() << '\n';
        do_read();
    }

  private:
    void do_read() {

        // It keeps the Session alive while asynchronous operations are outstanding.
        // Without it, the session could be destroyed while Asio is still accessing its socket or
        // buffers.
        auto self = shared_from_this();

        // The handler executes when a newline is received or an error occurs.
        boost::asio::async_read_until(
            socket_, buffer_, '\n', [this, self](error_code error, std::size_t /*length*/) {
                if (error) {
                    std::cout << "Client disconnected\n";

                    this->socket_.close();
                    return;
                }

                std::istream input(&buffer_);
                std::string message;
                std::getline(input, message);

                std::cout << "Received from Client: " << message << '\n';

                self->do_write(message);
            });
    }

    void do_write(const std::string& message) {
        std::string write_buffer = message + '\n';
        auto self = shared_from_this();

        boost::asio::async_write(
            socket_,
            boost::asio::buffer(write_buffer),
            [this, self, write_buffer](error_code error, std::size_t /*length*/) {
                if (error) {
                    std::cerr << "Write error: " << error.message() << '\n';

                    this->socket_.close();
                    return;
                }

                std::cout << "Send back to Client: " << write_buffer;

                // Continue receiving messages.
                self->do_read();
            });
    }

    tcp::socket socket_;
    boost::asio::streambuf buffer_;
};

// Server accepts multiple clients.
class Server {
  public:
    Server(boost::asio::io_context& io_context, unsigned short port)
        : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {
        // wait for client connection
        WaitForClientConnection();
    }

  private:
    void WaitForClientConnection() {
        acceptor_.async_accept([this](error_code error, tcp::socket socket) {
            // Triggered by incoming connection request
            if (!error) {
                // Create a session to handle this client
                std::cout << "[SERVER] Creating new client session...\n";
                std::make_shared<Session>(std::move(socket))->start();
            } else {
                std::cerr << "[SERVER] Accept error: " << error.message() << '\n';
            }

            // Wait for the next client
            WaitForClientConnection();
        });
    }

    tcp::acceptor acceptor_;
};

int main() {
    try {
        boost::asio::io_context io_context;

        Server server(io_context, config::SERVER_PORT);

        std::cout << "Async server listening on port " << config::SERVER_PORT << "\n";

        // This starts the event loop and dispatches completion handlers as operations complete.
        io_context.run();
    } catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
