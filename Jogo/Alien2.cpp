
#include "Jogador.h"
#include <fstream>
#include "Alien2.h"
using namespace Personagens;

int Personagens::Alien2::cont_aliens2 = 0;

Alien2::Alien2() : Inimigo(), rapidez(0), timer(0), y_base(0), x_base(0), nasceu(false), y_alvo_dash(-1), atirando(false), tempo_ataque(0) {
    cont_aliens2++;
    podeSofrerDano=true;
    direcao=false;

	sf::RectangleShape* shape = new sf::RectangleShape();
	shape->setFillColor(sf::Color(0x54270DFF));
	pHitbox = shape;
}

Alien2::~Alien2() {
    cont_aliens2--;
}

void Alien2::criar() {
    sizex = 35;
	sizey = 70;

	num_vidas = nivel_maldade+2;
    x = 1280;
	y_base = 80 + (rand() % 530);
	y=(y_base-40)+(rand() % 40);
	x_base=980 + (rand() % 40);

	vely=10+5*nivel_maldade;
	//rapidez=3+2*(rand()%100 + 1)/100.0;

	//velx=rapidez;

	criarSprite();
}
void Alien2::criar(int nivel) {
    nivel_maldade=nivel;
    sizex = 60;
	sizey = 120;

	num_vidas = 2*nivel_maldade+15;
    x = 1280;
	y_base = 80 + (rand() % 530);
	y=(y_base-50)+(rand() % 50);
	x_base=910 + (rand() % 30);

	tempo_ataque=1.5f + 0.5f*nivel_maldade;


	vely=0.5+0.5*nivel_maldade;
	//rapidez=3+2*(rand()%100 + 1)/100.0;

	//velx=rapidez;

	criarSprite();
}
void Alien2::salvar() {
	/*buffer << getTipo() << " "
	       << rapidez << " ";
	Inimigo::salvarDataBuffer();*/
}

void Alien2::carregar(std::ifstream& arquivo) {
    /*arquivo >> rapidez;
    Inimigo::carregar(arquivo);
    criarSprite();*/
}

void Alien2::danificar(Jogador* pJog) {
    pJog->operator--(1);
}

void Alien2::operator--(int dano) {
    Personagem::operator--(dano);
	setTexture("ship4_cinza.png");
	pHitbox->setFillColor(sf::Color(0xFFADADFF));
	timer=5;
}

void Alien2::executar() {
    //timer para voltar para a cor normal, se recebeu dano recentemente
    if(timer==1){
        setTexture("ship4.png");
        pHitbox->setFillColor(sf::Color(0x54270DFF));
        timer=0;
    }
    if(timer>0){
        timer--;
    }

    // Se NÃO está atacando no momento, tem chance de iniciar uma rajada
    if (!atirando) {
        atirar = false;
        if (rand() % 200 == 0) { // Chance de iniciar a rajada
            atirando = true;
            relogioAtaque.restart();
            relogioTiro.restart();
        }
    }
    // Se ESTÁ no meio de uma rajada (duração de 2.5 segundos)
    else {
        if (relogioAtaque.getElapsedTime().asSeconds() < tempo_ataque) {
            // Atira a cada 0.25 segundos (4 tiros por segundo = ~10 tiros na rajada)
            if (relogioTiro.getElapsedTime().asSeconds() >= 0.15f) {
                atirar = true;
                relogioTiro.restart();
            } else {
                atirar = false;
            }
        } else {
            // Acabaram os 2.5 segundos, encerra a rajada
            atirando = false;
            atirar = false;
        }
    }

    if(nasceu==false){
        velx=-5;
        mover(velx,0);
        if(x<=x_base){
            nasceu=true;
            velx=-1;
        }
    } else {


        if (y_alvo_dash >= 0.0f) {
            float vel_dash = 3.0f; // Ajuste para a velocidade rápida do seu jogo

            if (y < y_alvo_dash) {
                mover(0, vel_dash);
                if (y >= y_alvo_dash) { // Chegou no destino
                    y_base = y;          // Atualiza a nova área de patrulha
                    y_alvo_dash = -1.0f; // Volta ao movimento normal
                }
            } else {
                mover(0, -vel_dash);
                if (y <= y_alvo_dash) { // Chegou no destino
                    y_base = y;          // Atualiza a nova área de patrulha
                    y_alvo_dash = -1.0f; // Volta ao movimento normal
                }
            }
        }
        // MODO MOVIMENTO NORMAL
        else {
            // Chance aleatória de iniciar um impulso rápido (ex: 0,5% por frame -> 1 em 200)
            if (atirando==false && rand() % 200 == 0) {
                float distancia = 100.0f + (rand() % 201); // Sorteia entre 100 e 300 pixels
                int direcao_dash;
                if(y_base>500){
                    direcao_dash=-1;
                } else if (y_base<150){
                    direcao_dash=1;
                } else {
                    direcao_dash = (rand() % 2 == 0) ? 1 : -1;  // 1 para baixo, -1 para cima
                }

                y_alvo_dash = y + (distancia * direcao_dash);

                // Garante que o alvo não saia da tela (ex: janela com 720px de altura)
                if (y_alvo_dash < 100.0f) y_alvo_dash = 100.0f;
                if (y_alvo_dash > 550.0f) y_alvo_dash = 550.0f;
            }

            // Limites normais nos eixos Y e X
            if (y < y_base - 50 && vely < 0) vely = -vely;
            if (y > y_base + 50 && vely > 0) vely = -vely;
            if (x < x_base - 100 && velx < 0) velx = -velx;
            if (x > x_base + 100 && velx > 0) velx = -velx;

            // Pequenas mudanças aleatórias de direção
            if (rand()%140==0) velx = -velx;
            if (rand()%100==0) vely = -vely;

            mover(velx, vely);
        }

    }


}

void Alien2::mover(float velx, float vely) {
    x += velx;
	y += vely;
	pHitbox->move({velx, vely});
}

void Alien2::criarSprite() {
    setTexture("ship4.png");
    static_cast<sf::RectangleShape*>(pHitbox)->setSize({ sizex, sizey });
    pHitbox->setPosition({ x, y });

    sf::FloatRect limitesSprite = pSprite->getLocalBounds();
    pSprite->setOrigin({ limitesSprite.size.x / 2.0f, limitesSprite.size.y / 2.0f });
    //pSprite->setOrigin({ limitesSprite.size.x / 2.0f, limitesSprite.size.y / 2.0f });
    pSprite->setRotation(sf::degrees(-90.f));
    pSprite->setScale({ 0.4f, 0.4f});
}

void Alien2::atualizarSprite() {
    pSprite->setPosition({ x - 3.f + sizex / 2.0f, y + sizey / 2.0f });
    /*float scala = 1.2f;
    if (direcao) {
        pSprite->setScale({ scala, scala });
        pSprite->setOrigin({ 24.f, 32.f });
    }
    else {
        pSprite->setScale({ -scala, scala });
        pSprite->setOrigin({ 8.f, 32.f });
    }*/
}

std::string Alien2::getTipo() {
	return "Alien2";
}

int Alien2::getContAliens2() {
    return cont_aliens2;
}

void Alien2::resetarContadores() {
    cont_aliens2 = 0;
}
