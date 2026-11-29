#pragma once

#include "Inimigo.h"

namespace Personagens {
    class Alien2 : public Inimigo {
	private:
		float rapidez;
		int timer;
		static int cont_aliens2;
		int y_base;
		int x_base;
		bool nasceu;
		float y_alvo_dash;
		sf::Clock relogioAtaque;    // Controla quanto tempo dura o ataque (2.5s)
        sf::Clock relogioTiro;      // Controla o intervalo entre cada tiro da rajada
        bool atirando;
        float tempo_ataque;

	public:
		Alien2();
		~Alien2();

		void danificar(Jogador* p);
		void executar();
		void salvar();
		void carregar(std::ifstream& arquivo);
		void criar();
		void criar(int nivel);
		void mover(float velx, float vely);
		void criarSprite();
		void atualizarSprite();
		void operator--(int dano);
		std::string getTipo();
		static int getContAliens2();
		static void resetarContadores();
    };

}
