#pragma once

#include "Obstaculo.h"

namespace Obstaculos {
    class Bonus : public Obstaculo {
	private:
		int tipo;
		static int cont_bonus;

	public:
		Bonus();
		~Bonus();

		void executar();
		void salvar();
		void carregar(std::ifstream& arquivo);
		void criar();
		void obstaculizar(Jogador* pJog);
		void obstaculizar(Inimigo* p);
		void criarSprite();
		void atualizarSprite();
		std::string getTipo();
		static int getContBonus();
		static void resetarContadores();
    };

}

