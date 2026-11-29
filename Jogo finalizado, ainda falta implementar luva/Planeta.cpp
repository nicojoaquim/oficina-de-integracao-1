//#include "Jogador.h"
#include <fstream>
#include "Planeta.h"
using namespace Obstaculos;

int Obstaculos::Planeta::cont_planetas = 0;
Planeta::Planeta() : Obstaculo() {
    cont_planetas++;
    bloqueia_projeteis=false;
    colide=false;
	/*sf::RectangleShape* shape = new sf::RectangleShape();
	shape->setFillColor(sf::Color(0x54270DFF));
	pHitbox = shape;*/
}

Planeta::~Planeta() {
    cont_planetas--;
}

void Planeta::criar() {
    tamanho=50+(rand()%10);
    distancia=6+(rand()%7);

    sizex=tamanho*10 / distancia;
    sizey=sizex;

	x=1280;
	y=10+rand()%690;

	velx = -0.25f - 10.0f / distancia;

	criarSprite();
}

void Planeta::salvar() {
	buffer << getTipo() << " "
	       << tamanho << " "
	       << distancia << " ";
	Obstaculo::salvarDataBuffer();
}

void Planeta::carregar(std::ifstream& arquivo) {
    arquivo >> distancia;
    Obstaculo::carregar(arquivo);
    criarSprite();
}

void Planeta::obstaculizar(Jogador* pJog) {
    printf("planeta obstaculizou jogador");
}
void Planeta::obstaculizar(Inimigo* p){
}


void Planeta::executar() {
    x=x+velx;
}

void Planeta::criarSprite() {
    int numeroPlaneta = 18 + (rand() % 16); // Sorteia de 18 a 33
    std::string caminhoTextura = "planet_" + std::to_string(numeroPlaneta) + ".png";

    setTexture(caminhoTextura);
    pSprite->setColor(sf::Color(92, 55, 159));

    sf::FloatRect limitesSprite = pSprite->getLocalBounds();

    // Origem no canto superior esquerdo (x = borda esquerda da textura)
    pSprite->setOrigin({ 0.0f, 0.0f });

    if (limitesSprite.size.x > 0 && limitesSprite.size.y > 0) {
        float escalaX = static_cast<float>(sizex) / limitesSprite.size.x;
        float escalaY = static_cast<float>(sizey) / limitesSprite.size.y;
        pSprite->setScale({ escalaX, escalaY });
    }
}

void Planeta::atualizarSprite() {
    pSprite->setPosition({ x, y });
}

std::string Planeta::getTipo() {
	return "Planeta";
}

/*const int Planeta::getVidas (){
    if(x<-sizex){
        return 0;
    }
    return 1;
}*/
int Planeta::getContPlanetas() {
    return cont_planetas;
}

void Planeta::resetarContadores() {
    cont_planetas = 0;
}
