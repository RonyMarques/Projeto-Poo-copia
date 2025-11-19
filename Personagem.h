#ifndef PERSONAGEM_H
#define PERSONAGEM_H

#include <iostream>
#include <string>
#include <vector>
#include "Habilidade.h"

using namespace std;

class Personagem {
protected:
    string nome;
    int pontosVida;
    int pontosVidaMax;
    int forca;
    int defesa;
    string elementoNato;
    
    // Sistema de Nível
    int nivel;
    int xp;
    int xpParaProximoNivel;

public:
    vector<Habilidade> habilidades;

    Personagem(string n, int pv, int f, int d, string el = "Neutro");
    virtual ~Personagem() {}

    // Getters e Setters básicos
    string getNome() const { return nome; }
    string getElemento() const { return elementoNato; }
    int getPV() const { return pontosVida; }
    int getPVMax() const { return pontosVidaMax; }
    bool estaVivo() const { return pontosVida > 0; }

    // Métodos de Combate
    bool verificarCritico();
    virtual int atacar(Personagem& alvo) = 0; // Método puro
    void receberDano(int dano);
    int reduzirDanoPelaDefesa(int danoBase);

    // Métodos de Evolução
    void ganharXP(int xpRecebido);
    virtual void subirNivel();
    void mostrarStatus();
    void adicionarHabilidade(Habilidade h);
};

#endif