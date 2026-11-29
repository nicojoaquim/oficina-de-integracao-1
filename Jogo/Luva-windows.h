
#ifndef LUVA_H
#define LUVA_H

#include <windows.h>
#include <iostream>
#include <string>
#include <sstream>

class Luva {
private:
    HANDLE handler;
    bool conectado;
    COMSTAT status;
    DWORD erros;
    std::string acumuladorTexto;

public:
    // Variáveis públicas que guardam o ÚLTIMO valor lido em m/s²
    float aceleracaoX;
    float aceleracaoY;
    float aceleracaoZ;

    // Construtor: Abre e configura a porta COM automaticamente
    Luva(const char* portaCOM) {
        this->conectado = false;
        this->aceleracaoX = 0.0f;
        this->aceleracaoY = 0.0f;
        this->aceleracaoZ = 0.0f;
        this->acumuladorTexto = "";

        // Abre a conexao serial nativa do Windows
        this->handler = CreateFileA(static_cast<LPCSTR>(portaCOM),
                                    GENERIC_READ | GENERIC_WRITE,
                                    0, NULL, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, NULL);

        if (this->handler != INVALID_HANDLE_VALUE) {
            DCB dcbSerialParams = {0};

            if (GetCommState(this->handler, &dcbSerialParams)) {
                dcbSerialParams.BaudRate = CBR_115200; // Velocidade do ESP32
                dcbSerialParams.ByteSize = 8;
                dcbSerialParams.StopBits = ONESTOPBIT;
                dcbSerialParams.Parity = NOPARITY;
                dcbSerialParams.fDtrControl = DTR_CONTROL_ENABLE;

                if (SetCommState(handler, &dcbSerialParams)) {
                    this->conectado = true;
                    PurgeComm(this->handler, PURGE_RXCLEAR | PURGE_TXCLEAR);
                }
            }
        }
    }

    // Destrutor: Fecha a porta ao encerrar o programa
    ~Luva() {
        if (this->conectado) {
            this->conectado = false;
            CloseHandle(this->handler);
        }
    }

    bool estaConectado() { return this->conectado; }

    // Função que deve ser chamada UMA VEZ por frame dentro do loop do seu jogo
    void atualizar() {
        if (!this->conectado) return;

        char buffer;
        DWORD bytesRead;
        unsigned int toRead = 0;

        ClearCommError(this->handler, &this->erros, &this->status);

        // Se houver dados esperando no cabo USB, lê 1 caractere por vez
        while (this->status.cbInQue > 0) {
            toRead = 1;
            if (ReadFile(this->handler, &buffer, toRead, &bytesRead, NULL) && bytesRead > 0) {
                this->acumuladorTexto += buffer;

                // Se achou o fim da linha (\n), processa o pacote CSV completo
                size_t posicaoQuebra = this->acumuladorTexto.find("\n");
                if (posicaoQuebra != std::string::npos) {
                    std::string linhaCompleta = this->acumuladorTexto.substr(0, posicaoQuebra);
                    this->acumuladorTexto.erase(0, posicaoQuebra + 1);

                    std::stringstream ss(linhaCompleta);
                    std::string ax, ay, az, lx_str, ly_str, lz_str;

                    // Divide as 6 colunas enviadas pelo ESP32 (ax,ay,az,lx,ly,lz)
                    if (std::getline(ss, ax, ',') &&
                        std::getline(ss, ay, ',') &&
                        std::getline(ss, az, ',') &&
                        std::getline(ss, lx_str, ',') &&
                        std::getline(ss, ly_str, ',') &&
                        std::getline(ss, lz_str))
                    {
                        try {
                            // Atualiza as variáveis globais da luva com os floats prontos
                            this->aceleracaoX = std::stof(lx_str);
                            this->aceleracaoY = std::stof(ly_str);
                            this->aceleracaoZ = std::stof(lz_str);
                        } catch (...) {
                            // Ignora ruídos ou linhas incompletas
                        }
                    }
                }
            }
            ClearCommError(this->handler, &this->erros, &this->status); // Atualiza o status do buffer
        }
    }
};

#endif
