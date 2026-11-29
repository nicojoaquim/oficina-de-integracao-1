#pragma once

#include "Entidades.h"
#include "Personagens.h"
#include "Inimigo.h"
using namespace Entidades;

namespace Obstaculos {
	class Obstaculo : public Entidades::Entidade {
    public:
        bool colide;
        bool bloqueia_projeteis;
        bool danoso;

    protected:
        bool ativo;

	public:
		Obstaculo();
		~Obstaculo();

		void salvarDataBuffer();
		virtual const int getVidas();
		void desativar_obs();
		virtual void executar() = 0;
		virtual void salvar() = 0;
		virtual void criar() = 0;
		virtual void obstaculizar(Jogador* pJog) = 0;
		virtual void obstaculizar(Inimigo* p)=0;
		virtual std::string getTipo() = 0;
	};

}
