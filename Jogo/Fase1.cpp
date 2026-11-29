#include "Fases.h"
#include "Principal.h"
#include <chrono>
#include <fstream>
using namespace std;
#include "Alien1.h"
#include "Alien2.h"
#include "Planeta.h"
#include "Asteroide.h"
#include "Bonus.h"

using namespace Fases;

//FASE PRIMEIRA
FasePrimeira::FasePrimeira() : maxAlien1(1), maxAsteroide(1), proximo_marco(4), nivel(1), maxAlien2(0), Alien2atual(0) {
    criarSprite();
}
FasePrimeira::~FasePrimeira() {
    FasePrimeira::limpar();
}
void FasePrimeira::executar() {

    if (!recuperado) {
        pJog1->moverParaSpawn();

        criarObstaculos();
    }
    else {
        recuperar();
        recuperado = false;
    }

    while (Ente::pGG->isOpen() && pJogo->proxFase == 1) {

        Ente::pGG->atualizarEventos();
        Ente::pGG->clear();
        Ente::pGG->desenharEnte(this);
        Fase::executar();
        Ente::pGG->display();

        if(Obstaculos::Asteroide::getContAsteroides() < maxAsteroide){
            if(rand()%100==0){
                criarAsteroide();
            }
        }
        if(Obstaculos::Planeta::getContPlanetas() < 1){
            if(rand()%200==0){
                criarPlaneta();
            }
        }

        if(Obstaculos::Bonus::getContBonus() < 3){
            if(rand()%600==0){
                criarBonus();
            }
        }

        if(Personagens::Alien1::getContAliens() < maxAlien1 && Personagens::Alien1::getContAliens_cumulativo() <= proximo_marco){
            if(rand()%50==0){ //chance de criar um inimigo alien1
                criarAlien1();
            }
        }

        if(Personagens::Alien2::getContAliens2() < 1 && Personagens::Alien1::getContAliens_cumulativo() > proximo_marco ){
            proximo_marco=proximo_marco+nivel+2;
            nivel++;
            if((nivel+3)%6==0){         //nos niveis 3,9,15,21,etc o numero de aliens2 aumenta
                maxAlien2++;
            }
            if(nivel%2==0){             //nos niveis 2,4,6,8,etc o numero de aliens1 aumenta
                maxAlien1++;
            } else {                    //nos niveis 3,5,7,9,etc um ou mais aliens2 vao nascer, e o numero de asteroides aumenta
                if(maxAsteroide<6){
                    maxAsteroide++;
                }
                Alien2atual=maxAlien2;
            }
        }

        if(Alien2atual>0 && nivel%2==1 && Personagens::Alien2::getContAliens2() < maxAlien2){
            if(rand()%50==0){
                criarAlien2();
                Alien2atual--;
            }
        }

        //código para passar para a fase 2:
        /*if (pJogo->proxFase != 0) { //não executar quando o fase::executar deu gameover
            if (pJog1->getx() > 1250) {
                pJogo->proxFase = 2;
                limpar();
                return;
            }
        }*/
    }
}

void FasePrimeira::recuperar() {
    ifstream arquivo("save.txt");

    std::string tipo;
    while (arquivo >> tipo)
    {
        if (tipo == "Projetil")
        {
            int idAtirador;
            arquivo >> idAtirador;  //salva o id do atirador

            Personagem* pAtirador = lista_ents.buscarId(idAtirador);
            if(pAtirador!=NULL){
                Projetil* proj = new Projetil(pAtirador);
                //pAtirador->setProj(proj);
                proj->carregar(arquivo);
                lista_ents.incluir(static_cast<Entidade*>(proj));
                GC.incluirProjetil(proj);
            }
        }
    }
}

void FasePrimeira::criarAlien1() {
        Alien1* inim = new Alien1();
        inim->criar(nivel);
        lista_ents.incluir(static_cast<Entidade*>(inim));
        GC.incluirInimigo(static_cast<Inimigo*>(inim));
}
void FasePrimeira::criarAlien2() {
        Alien2* inim = new Alien2();
        inim->criar(nivel);
        lista_ents.incluir(static_cast<Entidade*>(inim));
        GC.incluirInimigo(static_cast<Inimigo*>(inim));
}
void FasePrimeira::criarPlaneta() {
        Planeta* novo_planeta = new Planeta();
        novo_planeta->criar();
        lista_ents.incluir(static_cast<Entidade*>(novo_planeta));
        GC.incluirObstaculo(static_cast<Obstaculo*>(novo_planeta));
}
void FasePrimeira::criarAsteroide() {
        Asteroide* novo_asteroide = new Asteroide();
        novo_asteroide->criar();
        lista_ents.incluir(static_cast<Entidade*>(novo_asteroide));
        GC.incluirObstaculo(static_cast<Obstaculo*>(novo_asteroide));
}
void FasePrimeira::criarBonus() {
        Bonus* novo_bonus = new Bonus();
        novo_bonus->criar();
        lista_ents.incluir(static_cast<Entidade*>(novo_bonus));
        GC.incluirObstaculo(static_cast<Obstaculo*>(novo_bonus));
}
void FasePrimeira::criarObstaculos() {
}

void FasePrimeira::criarSprite(){
    setTexture("fundo.png");
    pTexture->setRepeated(true);

    // Começa exatamente na ponta esquerda da imagem (pixel 0)
    scrollX = static_cast<float>(pTexture->getSize().x) - 1280.f;

    pSprite->setTextureRect(sf::IntRect({ 0, 0 }, { 1280, 720 }));
    pSprite->setRotation(sf::degrees(180.f));
    pSprite->setPosition({ 1280.f, 720.f });
    pSprite->setColor(sf::Color(255, 255, 255));
}

void FasePrimeira::atualizarSprite() {
    scrollX -= 0.25f;
    pSprite->setTextureRect(sf::IntRect({ static_cast<int>(scrollX), 0 }, { 1280, 720 }));
}

void FasePrimeira::limpar() {
    Fase::limpar();
    Personagens::Alien1::resetarContadores();
    Personagens::Alien2::resetarContadores();
    Obstaculos::Planeta::resetarContadores();
    Obstaculos::Asteroide::resetarContadores();
    maxAlien1=1;
    maxAsteroide=1;
    maxAlien2=0;
    Alien2atual=0;
    proximo_marco=4;
    nivel=1;
}
