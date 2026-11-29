#include "Jogador.h"
#include <fstream>

using namespace Personagens;

Jogador::Jogador() : Personagem(), luva("\\\\.\\COM4"), pontos(0), forca_andar(10), max_vidas(5), invulneravel(false), tirorapido(false), tempoInvencivel(0.3f), tempoTiroRapido(0), salvo(false), tecla_pressionada(false), poder_disponivel(false), poder_guardado(0), iconePoder(622.0f, 670.0f, 36.0f), arma_selecionada(0), numero_armas(2), tecla_trocar_pressionada(false), tirosNoSegundo(0), emCooldownArma1(false) {
    if (!luva.estaConectado()) {
        std::cout << "Aviso: Luva nao detectada na porta COM4. O jogo rodara sem luva." << std::endl;
    } else {
        std::cout << "Luva sincronizada com sucesso no motor do jogo!" << std::endl;
    }

    num_vidas=max_vidas;
	sizex = 45;
	sizey = 18;
	atribuirBotoes();

	sf::RectangleShape* shape = new sf::RectangleShape(sf::Vector2f(sizex, sizey));
	shape->setFillColor(sf::Color::Green);

	pHitbox = shape;
	criarSprite();
}

Jogador::~Jogador() {

}

void Jogador::atribuirBotoes(){
    botao_cima=sf::Keyboard::Key::W;
    botao_esquerda=sf::Keyboard::Key::A;
    botao_baixo=sf::Keyboard::Key::S;
    botao_direita=sf::Keyboard::Key::D;
    botao_atirar=sf::Keyboard::Key::Space;
    botao_poder=sf::Keyboard::Key::E;
    botao_trocar_arma=sf::Keyboard::Key::R;
}

void Jogador::executar() {

    luva.atualizar();

    float ax = luva.aceleracaoX;
    float ay = luva.aceleracaoY;
    float az = luva.aceleracaoZ;
    //printf("aceleracaox=%f aceleracaoy=%f aceleracaoz=%f \n",ax,ay,az);


    if(relogioDano.getElapsedTime().asSeconds()>tempoInvencivel && invulneravel){
        invulneravel=false;
        setTexture("jogador.png");
        pSprite->setTexture(*pTexture);
    }
    if(relogioTiroRapido.getElapsedTime().asSeconds()>tempoTiroRapido && tirorapido){
        tirorapido=false;
    }

    if (sf::Keyboard::isKeyPressed(botao_direita) && !sf::Keyboard::isKeyPressed(botao_esquerda)) {
        x += forca_andar;
    }
    else if (sf::Keyboard::isKeyPressed(botao_esquerda) && !sf::Keyboard::isKeyPressed(botao_direita)) {
        x -= forca_andar;
    }

    if (sf::Keyboard::isKeyPressed(botao_cima) && !sf::Keyboard::isKeyPressed(botao_baixo)) {
        y += forca_andar;
    }
    else if (sf::Keyboard::isKeyPressed(botao_baixo) && !sf::Keyboard::isKeyPressed(botao_cima)) {
        y -= forca_andar;
    }

    if(luva.aceleracaoX!=0){
        velx += 5*luva.aceleracaoX;
    }

    if(luva.aceleracaoY!=0){
        vely += 5*luva.aceleracaoY;
    }

    x+=velx;
    y+=vely;

    // 1. Verifica se a arma 1 está em penalidade de cooldown (0.6s)
    if (arma_selecionada == 1 && emCooldownArma1) {
        atirar = false;
        // Continua atualizando o estado da tecla para não engasgar quando o cooldown acabar
        if (!sf::Keyboard::isKeyPressed(botao_atirar)) {
            tecla_pressionada = false;
        }

        if (relogioCooldownArma1.getElapsedTime().asSeconds() >= 0.6f) {
            emCooldownArma1 = false;
            tirosNoSegundo = 0;
            relogioJanelaArma1.restart();
        }
    } else {
        // 2. Lógica original de disparo (funciona igual para arma 0 e arma 1 fora de cooldown)
        if (tirorapido) {
            if (sf::Keyboard::isKeyPressed(botao_atirar) && relogioTiro.getElapsedTime().asSeconds() >= 0.133f) {
                atirar = true;
                relogioTiro.restart();
            } else {
                atirar = false;
            }
        } else if (sf::Keyboard::isKeyPressed(botao_atirar)) {
            if (tecla_pressionada == false) {
                atirar = true;
                tecla_pressionada = true;
            } else {
                atirar = false;
            }
        } else {
            atirar = false;
            tecla_pressionada = false;
        }

        // 3. Contabiliza os tiros apenas se a arma 1 estiver selecionada
        if (arma_selecionada == 1) {
            // Se já passou 1 segundo desde o primeiro tiro da sequência, reseta a janela
            if (relogioJanelaArma1.getElapsedTime().asSeconds() >= 1.0f) {
                tirosNoSegundo = 0;
                relogioJanelaArma1.restart();
            }

            if (atirar) {
                // Inicia o cronômetro de 1s no primeiro tiro da sequência
                if (tirosNoSegundo == 0) {
                    relogioJanelaArma1.restart();
                }

                tirosNoSegundo++;

                // Se deu mais de 5 tiros (6º tiro) dentro de 1 segundo, ativa o cooldown de 0.4s
                if (tirosNoSegundo > 4) {
                    emCooldownArma1 = true;
                    relogioCooldownArma1.restart();
                }
            }
        }
    }



    if (sf::Keyboard::isKeyPressed(botao_poder) && poder_disponivel) {
        usarPoder();
    }

    if (sf::Keyboard::isKeyPressed(botao_trocar_arma)) {
        // Só troca se no frame anterior a tecla NÃO estava pressionada
        if (!tecla_trocar_pressionada) {
            arma_selecionada = (arma_selecionada + 1) % numero_armas;
            tecla_trocar_pressionada = true;
        }
    } else {
        // Quando soltar a tecla, libera para a próxima troca
        tecla_trocar_pressionada = false;
    }

	gravitar();
	//mover(velx, vely);
	//forca_andar = 5;

	pHitbox->setPosition({x, y});
}
void Jogador::salvar() {
	if (!salvo) {
		salvo = true;

		buffer	<< getTipo() << " "
				<< pontos << " "
				//<< relogioDano << " "
				<< tempoInvencivel << " "
				<< invulneravel << " "
				<< max_vidas << " "
				<< forca_andar << " "
				<< tecla_pressionada << " ";

		Personagem::salvarDataBuffer();
	}
}
void Jogador::carregar(std::ifstream& arquivo) {
    arquivo >> pontos >> /*relogioDano >>*/ tempoInvencivel >> invulneravel >> max_vidas >> forca_andar >> tecla_pressionada;
    Personagem::carregar(arquivo);
    pHitbox->setPosition({x, y});
}

void Jogador::criar(){
}

void Jogador::mover(float velx, float vely) {
	x += velx;
	y += vely;
	pHitbox->move({velx, vely});
}

void Jogador::operator--(int dano) {
	if (!invulneravel) {
		if (num_vidas > 0) {
            tempoInvencivel=0.3f;
			Personagem::operator--(dano);
			invulneravel=true;
            setTexture("jogadordano.png");
            pSprite->setTexture(*pTexture);
            moverParaSpawn();
		}
		relogioDano.restart();
	}
	else {
		std::cout << "Dano ignorado! Jogador invencivel por mais: " << (tempoInvencivel - relogioDano.getElapsedTime().asSeconds()) << "s" << std::endl;
	}
}
void Jogador::moverParaSpawn(){
    setPosition(100, 200);
}

void Jogador::operator++() {
	pontos++;
}

const int Jogador::getPontos() {
	return pontos;
}
void Jogador::setPontos(int p) { pontos = p; }
void Jogador::reset(){
    vely=0;
    num_vidas=max_vidas;
    pontos=0;
}

void Jogador::criarSprite(){
    setTexture("jogador.png");

    //pSprite->setTextureRect(sf::IntRect({ 0, 0 }, { 16, 16 }));

    sf::FloatRect limitesSprite = pSprite->getLocalBounds();
    pSprite->setOrigin({ limitesSprite.size.x / 2.0f, limitesSprite.size.y / 2.0f });
    pSprite->setScale({ -1.f, 1.f });

    pSprite->setRotation(sf::degrees(180.0f));
}

void Jogador::atualizarSprite() {
	pSprite->setPosition({ x + 0.6f * sizex, y + sizey });

}

std::string Jogador::getTipo() {
	return "Jogador";
}

void Jogador::colidir(Inimigo* pInim){
    pInim->danificar(this);
}

void Jogador::ganharVida(){
    num_vidas++;
}

void Jogador::ganharEscudo(){
    if(poder_guardado!=2){
        poder_guardado=2;
        poder_disponivel=true;
        iconePoder.setIcone("shield.png");
        iconePoder.mostrar();
    }
}

void Jogador::ativarEscudo(){
    setTexture("jogadorescudo2.png");
    invulneravel=true;
    tempoInvencivel=10.0f;
    relogioDano.restart();
}

void Jogador::ganharTiroRapido(){
    if(poder_guardado!=3){
        poder_guardado=3;
        poder_disponivel=true;
        iconePoder.setIcone("tirorapido.png");
        iconePoder.mostrar();
    }
}

void Jogador::ativarTiroRapido(){
    printf("ATIVOU TIRO RAPIDO\n");
    tirorapido=true;
    tempoTiroRapido=10.0f;
    relogioTiroRapido.restart();
}

void Jogador::usarPoder(){
    if(poder_guardado==2){
        ativarEscudo();
    } else if(poder_guardado==3){
        ativarTiroRapido();
    }
    poder_guardado=0;
    poder_disponivel=false;
    iconePoder.esconder();
}

int Jogador::getArma_selecionada() const {
    return arma_selecionada;
}
bool Jogador::getTirorapido() const {
    return tirorapido;
}

