#include "Icone.h"

Icone::Icone(float x, float y, float tamanho) :
    Ente(),
    x(x), y(y), tamanho(tamanho),
    visivel(true),
    arquivo("")
{
}

Icone::~Icone() {
}

void Icone::executar() {
    atualizarSprite();
}

void Icone::criarSprite() {
    if (arquivo.empty()) {
        return;
    }

    setTexture(arquivo);

    if (pSprite == NULL) {
        return;
    }

    sf::FloatRect limites = pSprite->getLocalBounds();

    // Origem em x = 0 e y = base da textura (necessário para o espelhamento vertical)
    pSprite->setOrigin({ 0.0f, limites.size.y });

    // Escala y negativa desfaz a inversão causada pelo eixo y invertido
    if (limites.size.x > 0 && limites.size.y > 0) {
        pSprite->setScale({  tamanho / limites.size.x,
                            -tamanho / limites.size.y });
    }

    atualizarSprite();
}

void Icone::atualizarSprite() {
    if (pSprite != NULL) {
        pSprite->setPosition({ x, y });
    }
}

void Icone::setIcone(const std::string& novoArquivo) {
    arquivo = novoArquivo;
    criarSprite();
}

void Icone::limpar() {
    arquivo = "";
    // O sprite antigo continua existindo, mas deveDesenhar() devolve false
}

void Icone::setPosicao(float novoX, float novoY) {
    x = novoX;
    y = novoY;
    atualizarSprite();
}

void Icone::setTamanho(float novoTamanho) {
    tamanho = novoTamanho;
    criarSprite();   // refaz a escala (não faz nada se não houver ícone)
}

void Icone::mostrar()  { visivel = true; }
void Icone::esconder() { visivel = false; }

bool Icone::temIcone() const {
    return !arquivo.empty();
}

bool Icone::deveDesenhar() const {
    return visivel && !arquivo.empty() && pSprite != NULL;
}
