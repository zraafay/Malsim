#include "../include/server/WebServerManager.h"
#include "../include/engine/ConfigParser.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <csignal>

static WebServerManager* g_server = nullptr;

void signalHandler(int signum) {
    (void)signum;
    std::cout << "\n\033[38;5;214m[MalSim-Web] Caught interrupt signal. Shutting down...\033[0m\n";
    if (g_server) {
        g_server->stop();
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    std::signal(SIGINT, signalHandler);

    // Load application configuration from data/config.cfg
    ConfigParser cfgParser;
    std::map<std::string, std::string> appCfg = cfgParser.loadAppConfig("../data/config.cfg");

    std::string host = "0.0.0.0";
    int         port = 8080;

    if (appCfg.count("server_host") && !appCfg.at("server_host").empty())
        host = appCfg.at("server_host");
    if (appCfg.count("server_port") && !appCfg.at("server_port").empty()) {
        try { port = std::stoi(appCfg.at("server_port")); }
        catch (...) { port = 8080; }
    }

    std::cout << "\n";
    std::cout << "\033[38;5;51m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    std::cout << "\033[38;5;51m  ║     \033[1;97m🌐  Advanced MalSim – Web Dashboard Server  🌐\033[38;5;51m          ║\033[0m\n";
    std::cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    std::cout << "\033[38;5;51m  ║  \033[38;5;245mServing on : \033[38;5;156mhttp://" << host << ":" << port << "\033[38;5;51m                        ║\033[0m\n";
    std::cout << "\033[38;5;51m  ║  \033[38;5;245mStatic root: \033[38;5;156m../frontend/\033[38;5;51m                                  ║\033[0m\n";
    std::cout << "\033[38;5;51m  ║  \033[38;5;245mConfig from: \033[38;5;156m../data/config.cfg\033[38;5;51m                            ║\033[0m\n";
    std::cout << "\033[38;5;51m  ║  \033[38;5;245mPress Ctrl+C to shut down.\033[38;5;51m                                 ║\033[0m\n";
    std::cout << "\033[38;5;51m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    WebServerManager server;
    g_server = &server;

    server.start(host, port);

    g_server = nullptr;
    std::cout << "\033[32m[MalSim-Web] Server shut down cleanly.\033[0m\n\n";

    return 0;
}
