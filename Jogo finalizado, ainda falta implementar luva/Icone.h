#pragma once
#include "Ente.h"
#include <string>

class Icone : public Ente {
private:
    float x, y;            // posição na tela (canto superior esquerdo)
    float tamanho;         // lado do ícone em pixels (quadrado)
    bool visivel;
    std::string arquivo;   // textura atual ("" = sem ícone)

public:
    Icone(float x = 0.0f, float y = 0.0f, float tamanho = 48.0f);
    ~Icone();

    void executar();
    void criarSprite();
    void atualizarSprite();

    // Troca o símbolo mostrado (ex.: ao pegar um poder)
    void setIcone(const std::string& novoArquivo);
    // Remove o símbolo (ex.: ao usar o poder)
    void limpar();

    void setPosicao(float novoX, float novoY);
    void setTamanho(float novoTamanho);

    void mostrar();
    void esconder();

    bool temIcone() const;
    // Use antes de chamar desenhar(): evita desenhar sem sprite ou escondido
    bool deveDesenhar() const;
};
