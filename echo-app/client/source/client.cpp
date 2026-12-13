#include "config.h"
#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <string>

using boost::asio::ip::tcp;
using boost::system::error_code;

class Client : public std::enable_shared_from_this<Client> {
  public:
    explicit Client(boost::asio::io_context& io_context)
        : socket_(io_context), reconnect_timer_(io_context), resolver(io_context) {}

    void SendMessage(const std::string& message) {
        auto self = shared_from_this();
        std::string fullMessage = message + "\n";
        boost::asio::async_write(socket_,
                                 boost::asio::buffer(fullMessage),
                                 [self, fullMessage](const auto& error, size_t length) {
                                     self->HandleWrite(error, length, fullMessage);
                                 });
    }

    void HandleWrite(const error_code& error, size_t bytesTransferred, const std::string& message) {
        if (!error) {
            std::cout << "Sent to Server: " << message;
            std::cout << "Bytes transferred: " << bytesTransferred << '\n';
        } else {
            std::cout << "Write error: " << error.message() << '\n';
        }
    }

    void handleDisconnect() {
        std::cout << "[CLIENT] Handling disconnection...\n";

        error_code ec;

        socket_.cancel(ec);

        // Close socket
        socket_.close(ec);

        if (ec) {
            std::cerr << "[CLIENT] Socket cleanup error: " << ec.message() << '\n';
        }
        // reconnect
        schedule_reconnect();
    }

    void HandleRead(const error_code& error, size_t /* bytesTransferred*/) {

        if (!error) {
            std::istream input(&response_);
            std::string receivedMessage;
            std::getline(input, receivedMessage);

            std::cout << "Received from Server: " << receivedMessage << '\n';
            std::cout << "----------------------------------------\n";

            start_read();
        } else {
            if (error == boost::asio::error::eof || error == boost::asio::error::connection_reset) {
                std::cout << "Peer disconnected\n";
                handleDisconnect();
            }
        }
    }

    void start_read() {
        auto self = shared_from_this();

        boost::asio::async_read_until(
            socket_, response_, '\n', [self](error_code error, std::size_t bytes) {
                self->HandleRead(error, bytes);
            });
    }

    void schedule_reconnect() {
        std::cout << "trying to reconnect...\n";
        auto self = shared_from_this();

        reconnect_timer_.expires_after(std::chrono::seconds(10));

        reconnect_timer_.async_wait([self](error_code timer_ec) {
            if (!timer_ec) {
                std::cout << "[Client] reconnect again\n";

                error_code close_ec;
                self->socket_.close(close_ec);

                self->start();
            }
        });
    }

    void HandleConnect(error_code error) {
        if (error) {
            std::cerr << "Connection failed: " << error.message() << '\n';

            // try again
            schedule_reconnect();
            return;
        }

        std::cout << "Connected to server\n";
        start_read();
    }

    void start() {
        auto self = shared_from_this();

        resolver.async_resolve(
            config::SERVER_ADDRESS,
            std::to_string(config::SERVER_PORT),
            [self](error_code error, const tcp::resolver::results_type& results) {
                if (error) {
                    std::cerr << "DNS resolution failed: " << error.message() << '\n';
                    self->schedule_reconnect();
                    return;
                }

                std::cout << "DNS resolution successful\n";

                boost::asio::async_connect(
                    self->socket_,
                    results,
                    [self](error_code error, const tcp::endpoint& /*endpoint*/) {
                        self->HandleConnect(error);
                    });
            });
    }

  private:
    boost::asio::steady_timer reconnect_timer_;
    boost::asio::streambuf response_;
    tcp::socket socket_;
    tcp::resolver resolver;
};

int main() {
    try {
        boost::asio::io_context io_context;

        // create the client
        auto client = std::make_shared<Client>(io_context);
        client->start();

        // Start console input thread
        std::thread inputThread([&io_context, &client] {
            std::string line;

            while (std::getline(std::cin, line)) {
                if (line == "exit") {
                    io_context.stop();
                    break;
                }

                // from the input thread, post a task into Asio's event queue.
                boost::asio::post(io_context, [&client, line]() { client->SendMessage(line); });
            }
        });
        //

        io_context.run();
        inputThread.join();
    } catch (const std::exception& e) {
        std::cerr << "Client error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
