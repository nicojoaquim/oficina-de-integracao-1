#pragma once
#include "Personagens.h"
#include "Inimigo.h"
//#include "Luva.h"
#include "Icone.h"

#define VALOR_INDICADOR 1120

using namespace Entidades;

namespace Personagens {
	class Jogador : public Personagem {
	protected:
	    sf::Keyboard::Key botao_cima;
	    sf::Keyboard::Key botao_esquerda;
	    sf::Keyboard::Key botao_baixo;
	    sf::Keyboard::Key botao_direita;
	    sf::Keyboard::Key botao_atirar;
	    sf::Keyboard::Key botao_poder;
	    sf::Keyboard::Key botao_trocar_arma;
		int pontos;
		sf::Clock relogioDano;
		sf::Clock relogioTiroRapido;
		sf::Clock relogioTiro;
		float tempoInvencivel;
		float tempoTiroRapido;
		bool invulneravel;
		bool tirorapido;
		int max_vidas;
		bool tecla_pressionada;
		//Luva luva;
		int arma_selecionada;
		int numero_armas;
		bool tecla_trocar_pressionada;
		sf::Clock relogioJanelaArma1;    // Conta a janela de 1 segundo
        sf::Clock relogioCooldownArma1;  // Conta a penalidade de 0.4s
        int tirosNoSegundo;              // Quantos tiros foram dados na janela atual (inicia em 0)
        bool emCooldownArma1;            // True quando a arma sobreaquece (inicia em false)


	public:
		bool salvo;
		float forca_andar;
		Icone iconePoder;
		bool poder_disponivel;
		int poder_guardado;

	public:
		Jogador();
		~Jogador();

		void atribuirBotoes();
		void executar();
		void salvar();
		void carregar(std::ifstream& arquivo);
		void criar();
		void mover(float velx, float vely);
		void operator--(int dano);
		void operator++();
		const int getPontos();
		void setPontos(int p);
		void reset();
		void moverParaSpawn();
		void criarSprite();
		void atualizarSprite();
		void colidir(Inimigo* pIn);
		void ganharVida();
		void ganharEscudo();
		void ganharTiroRapido();
		void usarPoder();
		void ativarEscudo();
		void ativarTiroRapido();
		int getArma_selecionada() const;
		bool getTirorapido() const;
		std::string getTipo();
	};
}
