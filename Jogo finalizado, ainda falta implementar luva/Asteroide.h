#pragma once

#include "Obstaculo.h"

namespace Obstaculos {
    class Asteroide : public Obstaculo {
	private:
		int tamanho;
		static int cont_asteroides;
        static const int COLUNAS = 7;
        static const int TOTAL_FRAMES = 48;
        sf::Vector2i tamanhoFrame;

	public:
		Asteroide();
		~Asteroide();

		void executar();
		void salvar();
		void carregar(std::ifstream& arquivo);
		void criar();
		void obstaculizar(Jogador* pJog);
		void obstaculizar(Inimigo* p);
		void criarSprite();
		void atualizarSprite();
		std::string getTipo();
		static int getContAsteroides();
		static void resetarContadores();
    };

}
