//#include "Jogador.h"
#include <fstream>
#include <random>
#include "Jogador.h"
#include "Asteroide.h"
using namespace Obstaculos;

int Obstaculos::Asteroide::cont_asteroides = 0;
Asteroide::Asteroide() : Obstaculo() {
    bloqueia_projeteis=true;
    cont_asteroides++;
	sf::RectangleShape* shape = new sf::RectangleShape();
	shape->setFillColor(sf::Color(0x54270DFF));
	pHitbox = shape;
}

Asteroide::~Asteroide() {
    cont_asteroides--;
}

void Asteroide::criar() {
    tamanho=70+(rand()%25);

	x=1280;
	y=5+rand()%690;

	velx = -5 - rand()%4;
	//velx = -2;

	criarSprite();
}

void Asteroide::salvar() {
	buffer << getTipo() << " "
	       << tamanho << " ";
	Obstaculo::salvarDataBuffer();
}

void Asteroide::carregar(std::ifstream& arquivo) {
    arquivo >> tamanho;
    Obstaculo::carregar(arquivo);
    criarSprite();
}

void Asteroide::obstaculizar(Jogador* pJog) {
    pJog->operator--(1);
}
void Asteroide::obstaculizar(Inimigo* p){
}


void Asteroide::executar() {
    x=x+velx;
    pHitbox->move({velx, vely});
}

void Asteroide::criarSprite() {
    setTexture("asteroid1.png");

    //pSprite->setColor(sf::Color(140, 140, 140));
    pSprite->setColor(sf::Color(250, 230, 255));

    // Tamanho de cada frame dentro da sprite sheet
    sf::Vector2u tamTextura = pSprite->getTexture().getSize();
    int linhas = (TOTAL_FRAMES + COLUNAS - 1) / COLUNAS;   // = 7
    tamanhoFrame = { static_cast<int>(tamTextura.x / COLUNAS),
                     static_cast<int>(tamTextura.y / linhas) };

    // Sorteia um frame aleatório e recorta a textura nele
    static std::mt19937 gerador(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, TOTAL_FRAMES - 1);
    int frame = dist(gerador);

    int coluna = frame % COLUNAS;
    int linha  = frame / COLUNAS;

    pSprite->setTextureRect(sf::IntRect(
        { coluna * tamanhoFrame.x, linha * tamanhoFrame.y },
        { tamanhoFrame.x, tamanhoFrame.y }
    ));

    // Origem no canto superior esquerdo
    pSprite->setOrigin({ 0.0f, 0.0f });

    // Escala baseada no tamanho de UM frame
    if (tamanhoFrame.x > 0 && tamanhoFrame.y > 0) {
        float escalaX = static_cast<float>(tamanho) / tamanhoFrame.x;
        float escalaY = static_cast<float>(tamanho) / tamanhoFrame.y;
        pSprite->setScale({ escalaX, escalaY });
    }

    sizex=tamanho*0.82;
    sizey=tamanho*0.65;
    static_cast<sf::RectangleShape*>(pHitbox)->setSize({ sizex, sizey });
    pHitbox->setPosition({ x, y });
}

void Asteroide::atualizarSprite() {
    pSprite->setPosition({ x-10.0, y-13.0 });
}

std::string Asteroide::getTipo() {
	return "Asteroide";
}

/*const int Asteroide::getVidas (){
    if(x<-sizex){
        return 0;
    }
    return 1;
}*/
int Asteroide::getContAsteroides() {
    return cont_asteroides;
}

void Asteroide::resetarContadores() {
    cont_asteroides = 0;
}
