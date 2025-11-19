#include <iostream>
#include <ctime>
#include "Batalha.h"

// Implementação da Batalha aqui para facilitar
bool Batalha::iniciarCombate(Personagem& heroi, Inimigo& inimigo) {
    cout << "\n========================================\n";
    cout << "!!! INIMIGO ENCONTRADO: " << inimigo.getNome() << " !!!\n";
    cout << "========================================\n";

    int rodada = 1;
    while (heroi.estaVivo() && inimigo.estaVivo()) {
        cout << "\n--- RODADA " << rodada << " ---\n";
        heroi.mostrarStatus();
        cout << "Inimigo: " << inimigo.getNome() << " (HP: " << inimigo.getPV() << "/" << inimigo.getPVMax() << ")\n";
        
        // MENU INTERATIVO
        cout << "\nSua vez! O que deseja fazer?\n";
        cout << "1. Atacar\n2. Fugir\nEscolha: ";
        
        int escolha;
        cin >> escolha;

        if (escolha == 2) {
            cout << "Voce fugiu da batalha!\n";
            return false; 
        }

        // 1. Turno do Jogador
        heroi.atacar(inimigo);

        if (!inimigo.estaVivo()) break;

        // 2. Turno do Inimigo (Simples delay pode ser adicionado com sleep se quiser)
        cout << "\n[Turno do Inimigo]\n";
        inimigo.atacar(heroi);

        if (!heroi.estaVivo()) break;

        rodada++;
    }

    if (heroi.estaVivo()) {
        cout << "\n*** VITORIA! ***\n";
        heroi.ganharXP(inimigo.recompensaXP);
        return true;
    } else {
        cout << "\n*** GAME OVER ***\nVoce foi derrotado...\n";
        return false;
    }
}

int main() {
    srand(time(0)); 

    cout << "Bem-vindo ao RPG de Turno no Terminal!\n";
    cout << "Escolha sua classe:\n1. Guerreiro\n2. Mago\n3. Arqueiro\nOpcao: ";
    int classe;
    cin >> classe;

    Personagem* jogador = nullptr;

    if (classe == 1) jogador = new Guerreiro("Arthur", 120, 20, 10, 5);
    else if (classe == 2) {
        jogador = new Mago("Merlin", 80, 10, 5, 40);
        jogador->adicionarHabilidade(Habilidade("Bola de Fogo", "Fogo", 35));
    }
    else jogador = new Arqueiro("Legolas", 100, 15, 8, 10);

    // Lista de inimigos para enfrentar sequencialmente
    vector<Inimigo*> inimigos;
    inimigos.push_back(new Inimigo("Goblin", "Monstro", "Terra", 50, 10, 2, 30));
    inimigos.push_back(new Inimigo("Orc", "Monstro", "Terra", 80, 15, 5, 60));
    inimigos.push_back(new Inimigo("Dragao de Gelo", "Chefe", "Gelo", 200, 25, 10, 500));

    // Loop do Jogo
    for (Inimigo* inimigo : inimigos) {
        if (!jogador->estaVivo()) break;
        
        bool vitoria = Batalha::iniciarCombate(*jogador, *inimigo);
        if (!vitoria && !jogador->estaVivo()) break; // Morreu
        
        if (vitoria) {
            cout << "\nPressione 1 para continuar para a proxima batalha: ";
            int dummy; cin >> dummy;
        }
    }

    cout << "\nFim de jogo. Obrigado por jogar!\n";
    
    // Limpeza de memória
    delete jogador;
    for(auto i : inimigos) delete i;

    return 0;
}