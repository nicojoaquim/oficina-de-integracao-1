#pragma once

#include "Projetil.h"
#include <fstream>
#include "Personagens.h"
#include "Jogador.h"
#include "Alien1.h"
#include "Alien2.h"

using namespace Entidades;

Projetil::Projetil() : Entidade(), pAtirador(NULL), ativo(false) {

}

Projetil::Projetil(Personagem* pAtirador_in) : Entidade(), ativo(true), pAtirador(pAtirador_in) {

    sizex = 10.0;
    sizey = 10.0;

    if (Personagens::Jogador* pJogador = dynamic_cast<Personagens::Jogador*>(pAtirador)) {
        // O atirador é um Jogador; verifica qual arma está selecionada
        switch (pJogador->getArma_selecionada()) {
            case 0: // Arma 0 (Padrão)
                velx = (35 + rand() % 10);
                if(pJogador->getTirorapido()){
                    vely = -2 + rand()%5;;
                } else {
                    vely = 0;
                }

                setTexture("bola.png");
                break;

            case 1: // Arma 1 (Ex: Tiro mais rápido / laser)
                velx = (5 + rand() % 2);
                vely = 0;
                sizex=35;
                sizey=35;
                setTexture("bola_especial_vermelha.png");
                break;

            default: // Segurança caso surja algum índice inesperado
                velx = (35 + rand() % 10);
                vely = 0;
                setTexture("bola.png");
                break;
        }
    }
    else if (dynamic_cast<Personagens::Alien1*>(pAtirador) != nullptr) {
        // Comportamento quando o atirador é um Alien1
        velx=(15+rand()%7);
        vely=(-5+rand()%11);
        setTexture("bola_verde.png");
    }
    else if (dynamic_cast<Personagens::Alien2*>(pAtirador) != nullptr) {
        // Comportamento quando o atirador é um Alien2
        velx=(15+rand()%7);
        vely=(-2+rand()%5);
        setTexture("bola_verde.png");
    }

    x=pAtirador->getx()+pAtirador->getSizex();
    y=pAtirador->gety()+pAtirador->getSizey()/2;

    if(pAtirador->direcao==false){
        velx=-velx;
    }


    sf::CircleShape* shape = new sf::CircleShape(sizex / 2.0f);

	shape->setFillColor(sf::Color(0x54270DFF));
	shape->setPosition({x, y});
	pHitbox = shape;
	criarSprite();
}

Projetil::~Projetil(){
    desativar();
}

void Projetil::criar(){

}

void Projetil::executar(){
    gravitar();
    x += velx;
    y += vely;
	pHitbox->move({velx, vely});
}
void Projetil::salvar(){
    if(pAtirador!=NULL){
        buffer  << getTipo() << " "
                << pAtirador->getId() << " "
                << ativo << " ";

        salvarDataBuffer();
    }
}

void Projetil::carregar(std::ifstream& arquivo) {
    arquivo >> ativo;
    Entidade::carregar(arquivo);
    pHitbox->setPosition({x, y});
}

const int Projetil::getVidas() {
    return (int)ativo;
}

void Projetil::desativar(){
    if(pAtirador!=NULL){
        //pAtirador->removeProj();
        pAtirador=NULL;
    }
    ativo=false;
}

Personagem* Projetil::getAtirador(){
    return pAtirador;
}


void Projetil::criarSprite() {
    sf::FloatRect limitesSprite = pSprite->getLocalBounds();
    pSprite->setOrigin({ limitesSprite.size.x / 2.0f, limitesSprite.size.y / 2.0f });

    if (limitesSprite.size.x > 0 && limitesSprite.size.y > 0) {
        float escalaX = static_cast<float>(sizex) / limitesSprite.size.x;
        float escalaY = static_cast<float>(sizey) / limitesSprite.size.y;
        pSprite->setScale({ 1.2*escalaX, 1.2*escalaY });
    }
}

void Projetil::atualizarSprite() {
    pSprite->setPosition({ pHitbox->getPosition().x + sizex/2.0f, pHitbox->getPosition().y + sizey/2.0f });
}

std::string Projetil::getTipo() {
    return "Projetil";
}
