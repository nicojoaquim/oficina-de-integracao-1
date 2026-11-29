//#include "Jogador.h"
#include <fstream>
#include <random>
#include "Jogador.h"
#include "Bonus.h"
using namespace Obstaculos;

int Obstaculos::Bonus::cont_bonus = 0;
Bonus::Bonus() : Obstaculo(), tipo(0) {
    bloqueia_projeteis=false;
    cont_bonus++;
	sf::RectangleShape* shape = new sf::RectangleShape();
	shape->setFillColor(sf::Color(0x54270DFF));
	pHitbox = shape;
}

Bonus::~Bonus() {
    cont_bonus--;
}

void Bonus::criar() {

    //tipo=1+rand()%0;
    tipo = 1 + rand() % 3;

    int tamanho=23;

    sizex=tamanho;
    sizey=tamanho;

	x=1280;
	y=5+rand()%700;

	velx = -2;

	criarSprite();
}

void Bonus::salvar() {
	buffer << getTipo() << " "
	       << tipo << " ";
	Obstaculo::salvarDataBuffer();
}

void Bonus::carregar(std::ifstream& arquivo) {
    arquivo >> tipo;
    Obstaculo::carregar(arquivo);
    criarSprite();
}

void Bonus::obstaculizar(Jogador* pJog) {
    if(tipo==1){
        pJog->ganharVida();
    } else if(tipo==2){
        pJog->ganharEscudo();
    } else if(tipo==3){
        pJog->ganharTiroRapido();
    }
    Obstaculo::desativar_obs();
}
void Bonus::obstaculizar(Inimigo* p){
}


void Bonus::executar() {
    x=x+velx;
    pHitbox->move({velx, vely});
}

void Bonus::criarSprite() {
    if(tipo==1){
        setTexture("health.png");
    } else if(tipo==2){
        setTexture("shield.png");
    } else if(tipo==3){
        setTexture("tirorapido.png");
    }
    static_cast<sf::RectangleShape*>(pHitbox)->setSize({ sizex, sizey });
    pHitbox->setPosition({ x, y });

    pSprite->setColor(sf::Color(240, 170, 256));

    sf::FloatRect limitesSprite = pSprite->getLocalBounds();

    // Origem no canto superior esquerdo (x = borda esquerda da textura)
    pSprite->setOrigin({ 0.0f, 0.0f });
    pSprite->setRotation(sf::degrees(-180.f));

    if (limitesSprite.size.x > 0 && limitesSprite.size.y > 0) {
        float escalaX = static_cast<float>(sizex) / limitesSprite.size.x;
        float escalaY = static_cast<float>(sizey) / limitesSprite.size.y;
        pSprite->setScale({ escalaX, escalaY });
    }
}

void Bonus::atualizarSprite() {
    pSprite->setPosition({ x+sizex, y+sizey });
}

std::string Bonus::getTipo() {
	return "Bonus";
}

/*const int Bonus::getVidas (){
    if(x<-sizex){
        return 0;
    }
    return 1;
}*/
int Bonus::getContBonus() {
    return cont_bonus;
}

void Bonus::resetarContadores() {
    cont_bonus = 0;
}

