#include "Obstaculo.h"
#include "Personagens.h"
#include <fstream>

using namespace Personagens;
using namespace Obstaculos;

Obstaculo::Obstaculo() : Entidades::Entidade(), colide(true), bloqueia_projeteis(false), danoso(false), ativo(true) {
}
Obstaculo::~Obstaculo() {
    desativar_obs();
}

void Obstaculo::salvarDataBuffer() {
    buffer	<< colide << " "
            << danoso << " ";

	Entidade::salvarDataBuffer();
}
const int Obstaculo::getVidas() {
    return (int)ativo;
}
void Obstaculo::desativar_obs(){
    ativo=false;
}

