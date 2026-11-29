#pragma once

#include "Obstaculo.h"

namespace Obstaculos {
    class Planeta : public Obstaculo {
	private:
		int tamanho;
		int distancia;
		static int cont_planetas;

	public:
		Planeta();
		~Planeta();

		void executar();
		void salvar();
		void carregar(std::ifstream& arquivo);
		void criar();
		void obstaculizar(Jogador* pJog);
		void obstaculizar(Inimigo* p);
		void criarSprite();
		void atualizarSprite();
		std::string getTipo();
		static int getContPlanetas();
		static void resetarContadores();
    };

}
