/*
#ifndef LUVA_H
#define LUVA_H

#include <iostream>
#include <string>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <errno.h>

class Luva {
private:
    int handler;
    bool conectado;
    std::string acumuladorTexto;

public:
    // Último valor lido em m/s²
    float aceleracaoX;
    float aceleracaoY;
    float aceleracaoZ;

    // Construtor: abre e configura a porta serial
    Luva(const char* portaCOM) {
        conectado = false;

        aceleracaoX = 0.0f;
        aceleracaoY = 0.0f;
        aceleracaoZ = 0.0f;

        acumuladorTexto = "";

        // Abre a porta serial no Linux
        handler = open(portaCOM, O_RDWR | O_NOCTTY | O_NONBLOCK);

        if (handler < 0) {
            std::cerr << "Erro ao abrir porta serial: "
                      << strerror(errno) << std::endl;
            return;
        }

        struct termios configuracao;

        if (tcgetattr(handler, &configuracao) != 0) {
            std::cerr << "Erro ao obter configuração serial."
                      << std::endl;
            close(handler);
            handler = -1;
            return;
        }

        // Configuração da comunicação serial
        cfsetispeed(&configuracao, B115200);
        cfsetospeed(&configuracao, B115200);

        configuracao.c_cflag &= ~PARENB;   // Sem paridade
        configuracao.c_cflag &= ~CSTOPB;   // 1 stop bit
        configuracao.c_cflag &= ~CSIZE;
        configuracao.c_cflag |= CS8;       // 8 bits

        configuracao.c_cflag |= CREAD | CLOCAL;

        configuracao.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
        configuracao.c_iflag &= ~(IXON | IXOFF | IXANY);
        configuracao.c_iflag &= ~(IGNBRK | BRKINT | PARMRK |
                                  ISTRIP | INLCR | IGNCR | ICRNL);

        configuracao.c_oflag &= ~OPOST;

        // Leitura não bloqueante
        configuracao.c_cc[VMIN] = 0;
        configuracao.c_cc[VTIME] = 0;

        if (tcsetattr(handler, TCSANOW, &configuracao) != 0) {
            std::cerr << "Erro ao configurar porta serial."
                      << std::endl;
            close(handler);
            handler = -1;
            return;
        }

        // Limpa os buffers
        tcflush(handler, TCIOFLUSH);

        conectado = true;

        std::cout << "Luva conectada com sucesso!" << std::endl;
    }

    // Destrutor
    ~Luva() {
        if (conectado) {
            conectado = false;
            close(handler);
        }
    }

    bool estaConectado() {
        return conectado;
    }

    // Atualiza os valores recebidos do ESP32
    void atualizar() {
        if (!conectado) return;

        char buffer[256];

        ssize_t bytesRead = read(handler, buffer, sizeof(buffer));

        if (bytesRead > 0) {
            acumuladorTexto.append(buffer, bytesRead);

            size_t posicaoQuebra;

            while ((posicaoQuebra = acumuladorTexto.find('\n'))
                   != std::string::npos) {

                std::string linhaCompleta =
                    acumuladorTexto.substr(0, posicaoQuebra);

                acumuladorTexto.erase(0, posicaoQuebra + 1);

                // Remove retorno de carro, caso exista
                if (!linhaCompleta.empty() &&
                    linhaCompleta.back() == '\r') {
                    linhaCompleta.pop_back();
                }

                std::stringstream ss(linhaCompleta);

                std::string ax, ay, az;
                std::string lx_str, ly_str, lz_str;

                // Recebe as seis colunas CSV
                if (std::getline(ss, ax, ',') &&
                    std::getline(ss, ay, ',') &&
                    std::getline(ss, az, ',') &&
                    std::getline(ss, lx_str, ',') &&
                    std::getline(ss, ly_str, ',') &&
                    std::getline(ss, lz_str)) {

                    try {
                        aceleracaoX = std::stof(lx_str);
                        aceleracaoY = std::stof(ly_str);
                        aceleracaoZ = std::stof(lz_str);
                    }
                    catch (...) {
                        // Ignora linhas inválidas
                    }
                }
            }
        }
        else if (bytesRead < 0 &&
                 errno != EAGAIN &&
                 errno != EWOULDBLOCK &&
                 errno != EINTR) {
            std::cerr << "Erro na leitura serial: "
                      << strerror(errno) << std::endl;
        }
    }
};

#endif
*/
