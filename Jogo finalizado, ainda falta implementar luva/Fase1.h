#pragma once

#include "Fases.h"

class Jogo;

namespace Fases {

	class FasePrimeira : public Fase {
	private:
        int maxAlien1;
        int maxAsteroide;
        int maxAlien2;
        int Alien2atual;
        int proximo_marco;
        int nivel;
	public:
		FasePrimeira();
		~FasePrimeira();
		void executar();
		void limpar() override;

	protected:
	    void recuperar();
		void criarAlien1();
		void criarAlien2();
		void criarPlaneta();
		void criarAsteroide();
		void criarBonus();
		void criarObstaculos();
		void criarSprite();
		void atualizarSprite();
	};
}

