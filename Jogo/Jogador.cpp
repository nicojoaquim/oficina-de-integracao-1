
#include "Jogador.h"
#include <fstream>
#include <iostream>
#include <cstdio>
#include <string>
#include <atomic>
#include <thread>
#include <mutex>
#include <chrono>
#include <cmath>

#include <curl/curl.h>

// Valores compartilhados com a thread de leitura.
static std::atomic<float> sensorGX(0.0f);
static std::atomic<float> sensorGY(0.0f);
static std::atomic<float> sensorGZ(0.0f);
static std::atomic<float> sensorAX(0.0f);
static std::atomic<float> sensorAY(0.0f);
static std::atomic<float> sensorAZ(0.0f);
static std::atomic<int> sensorFlex1(-1);
static std::atomic<int> sensorFlex2(-1);
static std::atomic<int> sensorFlex3(-1);
static std::atomic<bool> sensoresDisponiveis(false);

// Recebe os dados enviados pelo ESP32 via HTTP no Linux.
static size_t escreverResposta(
    void* conteudo,
    size_t tamanho,
    size_t quantidade,
    void* usuario
) {
    size_t total = tamanho * quantidade;

    std::string* resposta =
        static_cast<std::string*>(usuario);

    // Limita o tamanho da resposta para evitar excesso de memória.
    if (resposta->size() + total > 2048) {
        return 0;
    }

    resposta->append(
        static_cast<char*>(conteudo),
        total
    );

    return total;
}
static bool receberSensoresJogador(
    float& gyroX,
    float& gyroY,
    float& gyroZ,
    float& acelX,
    float& acelY,
    float& acelZ,
    int& flex1,
    int& flex2,
    int& flex3
) {
    static std::once_flag curlInicializado;

    static bool curlDisponivel = false;

    std::call_once(curlInicializado, []() {
        curlDisponivel =
            (curl_global_init(CURL_GLOBAL_DEFAULT) == CURLE_OK);
    });

    if (!curlDisponivel) {
        return false;
    }

    CURL* requisicao = curl_easy_init();

    if (!requisicao) {
        return false;
    }

    std::string resposta;

    curl_easy_setopt(
        requisicao,
        CURLOPT_URL,
        "http://192.168.4.1/sensores"
    );

    curl_easy_setopt(
        requisicao,
        CURLOPT_WRITEFUNCTION,
        escreverResposta
    );

    curl_easy_setopt(
        requisicao,
        CURLOPT_WRITEDATA,
        &resposta
    );

    curl_easy_setopt(
        requisicao,
        CURLOPT_CONNECTTIMEOUT_MS,
        150L
    );

    curl_easy_setopt(
        requisicao,
        CURLOPT_TIMEOUT_MS,
        300L
    );

    curl_easy_setopt(
        requisicao,
        CURLOPT_NOSIGNAL,
        1L
    );

    curl_easy_setopt(
        requisicao,
        CURLOPT_FOLLOWLOCATION,
        0L
    );

    CURLcode resultado = curl_easy_perform(requisicao);

    long codigoHTTP = 0;

    if (resultado == CURLE_OK) {
        curl_easy_getinfo(
            requisicao,
            CURLINFO_RESPONSE_CODE,
            &codigoHTTP
        );
    }

    curl_easy_cleanup(requisicao);

    if (resultado != CURLE_OK || codigoHTTP != 200) {
        return false;
    }

    float ax, ay, az, gx, gy, gz;
    int f1, f2, f3;

    if (sscanf(
        resposta.c_str(),
        "AX:%f AY:%f AZ:%f GX:%f GY:%f GZ:%f FLEX1:%d FLEX2:%d FLEX3:%d",
        &ax, &ay, &az,
        &gx, &gy, &gz,
        &f1, &f2, &f3
    ) == 9) {

        gyroX = gx;
        gyroY = gy;
        gyroZ = gz;

        acelX = ax;
        acelY = ay;
        acelZ = az;

        flex1 = f1;
        flex2 = f2;
        flex3 = f3;

        return true;
    }

    return false;
}

// Executa a comunicação Wi-Fi fora da thread gráfica.
static void iniciarLeituraSensoresEmSegundoPlano()
{
    static std::once_flag inicio;

    std::call_once(inicio, []() {
        std::thread([]() {

            while (true) {

                float gx, gy, gz, ax, ay, az;
                gx = gy = gz = 0.0f;
                ax = ay = az = 0.0f;
                int flex1 = -1, flex2 = -1, flex3 = -1;

                if (receberSensoresJogador(
                    gx, gy, gz,
                    ax, ay, az,
                    flex1, flex2, flex3
                )) {

                    sensorGX.store(gx);
                    sensorGY.store(gy);
                    sensorGZ.store(gz);

                    sensorAX.store(ax);
                    sensorAY.store(ay);
                    sensorAZ.store(az);

                    sensorFlex1.store(flex1);
                    sensorFlex2.store(flex2);
                    sensorFlex3.store(flex3);

                    sensoresDisponiveis.store(true);
                }

                std::this_thread::sleep_for(
                    std::chrono::milliseconds(15)
                );
            }

            }).detach();
        });
}

using namespace Personagens;

Jogador::Jogador() :
    Personagem(),
    pontos(0),
    forca_andar(10),
    max_vidas(5),
    invulneravel(false),
    tirorapido(false),
    tempoInvencivel(0.3f),
    tempoTiroRapido(0),
    salvo(false),
    tecla_pressionada(false),
    poder_disponivel(false),
    poder_guardado(0),
    iconePoder(622.0f, 670.0f, 36.0f),
    arma_selecionada(0),
    numero_armas(2),
    tecla_trocar_pressionada(false),
    tirosNoSegundo(0),
    emCooldownArma1(false)
{
    num_vidas = max_vidas;
    sizex = 45;
    sizey = 18;

    atribuirBotoes();

    sf::RectangleShape* shape =
        new sf::RectangleShape(sf::Vector2f(sizex, sizey));

    shape->setFillColor(sf::Color::Green);

    pHitbox = shape;

    criarSprite();
}

Jogador::~Jogador() {}

void Jogador::atribuirBotoes() {
    botao_cima = sf::Keyboard::Key::W;
    botao_esquerda = sf::Keyboard::Key::A;
    botao_baixo = sf::Keyboard::Key::S;
    botao_direita = sf::Keyboard::Key::D;
    botao_atirar = sf::Keyboard::Key::Space;
    botao_poder = sf::Keyboard::Key::E;
    botao_trocar_arma = sf::Keyboard::Key::R;
}

void Jogador::executar() {

    if (relogioDano.getElapsedTime().asSeconds() > tempoInvencivel && invulneravel) {
        invulneravel = false;
        setTexture("jogador.png");
        pSprite->setTexture(*pTexture);
    }
    if(relogioTiroRapido.getElapsedTime().asSeconds()>tempoTiroRapido && tirorapido){
        tirorapido=false;
    }

    // MOVIMENTAÇÃO PELO TECLADO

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

    // INICIA LEITURA DOS SENSORES

    iniciarLeituraSensoresEmSegundoPlano();

    if (sensoresDisponiveis.load()) {

        const float acelX = sensorAX.load();
        const float acelY = sensorAY.load();

        /*if (acelY > 0.4f) {
            y -= forca_andar;
        }
        else if (acelY < -0.1f) {
            y += forca_andar;
        }

        if (acelX < -0.7f) {
            x += forca_andar;
        }
        else if (acelX > 0.3f) {
            x -= forca_andar;
        }*/


        if (acelY > 0.7f) {
            y -= forca_andar;
        }
        else if (acelY > 0.5f){
            y -= 0.5*forca_andar;

        }
        else if (acelY < -0.4f) {
            y += forca_andar;
        }
        else if (acelY < -0.2f){
            y += 0.5*forca_andar;
        }

        if (acelX < -1.0f) {
            x += forca_andar;
        }
        else if (acelX <-0.8f){
            x += 0.5*forca_andar;

        }
        else if (acelX > 0.4f) {
            x -= forca_andar;
        }
        else if (acelX > 0.3f){
            x -= 0.5*forca_andar;
        }
    }

    // COMANDOS DA LUVA

    const int flex2 = sensorFlex2.load();

    bool flex2_ativo = (sensoresDisponiveis.load() &&
        flex2 >= 0 && flex2 < VALOR_INDICADOR);

    // Flex2 funciona como uma segunda tecla Espaço.
    bool comandoAtirar =
        sf::Keyboard::isKeyPressed(botao_atirar) || flex2_ativo;

    // GIROSCÓPIO Z

    static bool giroTrocaAtivo = false;
    static bool giroPoderAtivo = false;

    bool gestoTrocarArma = false;
    bool gestoUsarPoder = false;

    const float gyroZ = sensorGZ.load();

    const float LIMITE_GIRO = 200.0f;
    const float LIMITE_REARME = 40.0f;

    if (sensoresDisponiveis.load()) {

        // Giro anti-horário: trocar arma.
        if (gyroZ < -LIMITE_GIRO && !giroTrocaAtivo) {
            gestoTrocarArma = true;
            giroTrocaAtivo = true;
        }

        // Giro horário: ativar power-up.
        if (gyroZ > 150 && !giroPoderAtivo) {
            gestoUsarPoder = true;
            giroPoderAtivo = true;
        }

        // Rearma os gestos quando o movimento termina.
        if (std::abs(gyroZ) < LIMITE_REARME) {
            giroTrocaAtivo = false;
            giroPoderAtivo = false;
        }
    }

    // SISTEMA DE DISPARO

    if (arma_selecionada == 1 && emCooldownArma1) {

        atirar = false;

        if (!comandoAtirar) {
            tecla_pressionada = false;
        }

        if (relogioCooldownArma1.getElapsedTime().asSeconds() >= 0.6f) {
            emCooldownArma1 = false;
            tirosNoSegundo = 0;
            relogioJanelaArma1.restart();
        }
    }
    else {

        if (tirorapido) {

            if (comandoAtirar &&
                relogioTiro.getElapsedTime().asSeconds() >= 0.133f) {

                atirar = true;
                relogioTiro.restart();
            }
            else {
                atirar = false;
            }
        }
        else if (comandoAtirar) {

            if (!tecla_pressionada) {
                atirar = true;
                tecla_pressionada = true;
            }
            else {
                atirar = false;
            }
        }
        else {
            atirar = false;
            tecla_pressionada = false;
        }

        // CONTABILIZA TIROS DA ARMA 1

        if (arma_selecionada == 1) {

            if (relogioJanelaArma1.getElapsedTime().asSeconds() >= 1.0f) {
                tirosNoSegundo = 0;
                relogioJanelaArma1.restart();
            }

            if (atirar) {

                if (tirosNoSegundo == 0) {
                    relogioJanelaArma1.restart();
                }

                tirosNoSegundo++;

                if (tirosNoSegundo > 4) {
                    emCooldownArma1 = true;
                    relogioCooldownArma1.restart();
                }
            }
        }
    }

    // POWER-UP: TECLADO OU GIRO Z HORÁRIO

    if ((sf::Keyboard::isKeyPressed(botao_poder) || gestoUsarPoder)
        && poder_disponivel) {

        usarPoder();
    }

    // TROCA DE ARMA: TECLADO OU GIRO Z ANTI-HORÁRIO

    bool comandoTrocarArma =
        sf::Keyboard::isKeyPressed(botao_trocar_arma) || gestoTrocarArma;

    if (comandoTrocarArma) {

        if (!tecla_trocar_pressionada) {
            arma_selecionada = (arma_selecionada + 1) % numero_armas;
            tecla_trocar_pressionada = true;
        }
    }
    else {
        tecla_trocar_pressionada = false;
    }

    pHitbox->setPosition({ x, y });
}

void Jogador::salvar() {
    if (!salvo) {
        salvo = true;

        buffer << getTipo() << " "
            << pontos << " "
            << tempoInvencivel << " "
            << invulneravel << " "
            << max_vidas << " "
            << forca_andar << " "
            << tecla_pressionada << " ";

        Personagem::salvarDataBuffer();
    }
}

void Jogador::carregar(std::ifstream& arquivo) {
    arquivo >> pontos >> tempoInvencivel >> invulneravel
        >> max_vidas >> forca_andar >> tecla_pressionada;

    Personagem::carregar(arquivo);

    pHitbox->setPosition({ x, y });
}

void Jogador::criar() {
}

void Jogador::mover(float velx, float vely) {
    x += velx;
    y += vely;
    pHitbox->move({ velx, vely });
}

void Jogador::operator--(int dano) {
    if (!invulneravel) {
        if (num_vidas > 0) {
            Personagem::operator--(dano);
            invulneravel = true;
            setTexture("jogadordano.png");
            pSprite->setTexture(*pTexture);
            moverParaSpawn();
        }

        relogioDano.restart();
    }
    else {
        std::cout << "Dano ignorado! Jogador invencivel por mais: "
            << (tempoInvencivel - relogioDano.getElapsedTime().asSeconds())
            << "s" << std::endl;
    }
}

void Jogador::moverParaSpawn() {
    setPosition(100, 200);
}

void Jogador::operator++() {
    pontos++;
}

const int Jogador::getPontos() {
    return pontos;
}

void Jogador::setPontos(int p) {
    pontos = p;
}

void Jogador::reset() {
    vely = 0;
    num_vidas = max_vidas;
    pontos = 0;
}

void Jogador::criarSprite() {
    setTexture("jogador.png");

    sf::FloatRect limitesSprite = pSprite->getLocalBounds();

    pSprite->setOrigin({
        limitesSprite.size.x / 2.0f,
        limitesSprite.size.y / 2.0f
        });

    pSprite->setScale({ -1.f, 1.f });

    pSprite->setRotation(sf::degrees(180.0f));
}

void Jogador::atualizarSprite() {
    pSprite->setPosition({ x + 0.6f * sizex, y + sizey });

    if (direcao) {
    }
    else {
    }
}

std::string Jogador::getTipo() {
    return "Jogador";
}

// COLISÃO

void Jogador::colidir(Inimigo* pInim)
{
    pInim->danificar(this);
}

void Jogador::ganharVida() {
    num_vidas++;
}

void Jogador::ganharEscudo() {
    if (poder_guardado != 2) {
        poder_guardado = 2;
        poder_disponivel = true;
        iconePoder.setIcone("shield.png");
        iconePoder.mostrar();
    }
}

void Jogador::ativarEscudo() {
    setTexture("jogadorescudo2.png");
    invulneravel = true;
    tempoInvencivel = 10.0f;
    relogioDano.restart();
}

void Jogador::ganharTiroRapido() {
    if (poder_guardado != 3) {
        poder_guardado = 3;
        poder_disponivel = true;
        iconePoder.setIcone("tirorapido.png");
        iconePoder.mostrar();
    }
}

void Jogador::ativarTiroRapido() {
    printf("ATIVOU TIRO RAPIDO\n");
    tirorapido = true;
    tempoTiroRapido = 10.0f;
    relogioTiroRapido.restart();
}

void Jogador::usarPoder() {
    if (poder_guardado == 2) {
        ativarEscudo();
    }
    else if (poder_guardado == 3) {
        ativarTiroRapido();
    }
    poder_guardado = 0;
    poder_disponivel = false;
    iconePoder.esconder();
}

int Jogador::getArma_selecionada() const {
    return arma_selecionada;
}
bool Jogador::getTirorapido() const {
    return tirorapido;
}
