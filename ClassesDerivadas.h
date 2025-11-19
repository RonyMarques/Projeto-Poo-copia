#ifndef CLASSES_DERIVADAS_H
#define CLASSES_DERIVADAS_H

#include "Personagem.h"

// --- GUERREIRO ---
class Guerreiro : public Personagem {
public:
    int resistenciaEscudo;
    Guerreiro(string n, int pv, int f, int d, int re) 
        : Personagem(n, pv, f, d, "Terra"), resistenciaEscudo(re) {}

    int atacar(Personagem& alvo) override {
        int danoBase = forca;
        if (verificarCritico()) { danoBase = (int)(danoBase * 1.5); cout << "(CRITICO!) "; }
        
        int danoFinal = alvo.reduzirDanoPelaDefesa(danoBase);
        cout << nome << " golpeia " << alvo.getNome() << " causando " << danoFinal << " de dano!\n";
        alvo.receberDano(danoFinal);
        return danoFinal;
    }
};

// --- MAGO ---
class Mago : public Personagem {
public:
    int pontosMagia;
    Mago(string n, int pv, int f, int d, int mp) 
        : Personagem(n, pv, f, d, "Fogo"), pontosMagia(mp) {}

    int atacar(Personagem& alvo) override {
        int danoCalculado = forca;
        string nomeAtaque = "Ataque Basico";

        // Se tiver habilidade, usa a primeira
        if (!habilidades.empty()) {
            Habilidade h = habilidades[0];
            float mult = h.obterMultiplicador(alvo.getElemento());
            danoCalculado = (int)((forca + h.danoBase + (pontosMagia / 5)) * mult);
            nomeAtaque = h.nome;
            if (mult > 1.0f) cout << "(SUPER EFETIVO!) ";
        }

        int danoFinal = alvo.reduzirDanoPelaDefesa(danoCalculado);
        cout << nome << " lança " << nomeAtaque << " em " << alvo.getNome() << " causando " << danoFinal << " de dano!\n";
        alvo.receberDano(danoFinal);
        return danoFinal;
    }
};

// --- ARQUEIRO ---
class Arqueiro : public Personagem {
public:
    int agilidade;
    Arqueiro(string n, int pv, int f, int d, int a) 
        : Personagem(n, pv, f, d, "Eletrico"), agilidade(a) {}

    int atacar(Personagem& alvo) override {
        int danoBase = forca + agilidade;
        if (verificarCritico()) { danoBase = (int)(danoBase * 1.5); cout << "(HEADSHOT!) "; }
        
        int danoFinal = alvo.reduzirDanoPelaDefesa(danoBase);
        cout << nome << " dispara em " << alvo.getNome() << " causando " << danoFinal << " de dano!\n";
        alvo.receberDano(danoFinal);
        return danoFinal;
    }
};

// --- INIMIGO ---
class Inimigo : public Personagem {
public:
    string tipoInimigo;
    int recompensaXP;

    Inimigo(string n, string t, string el, int pv, int f, int d, int xp)
        : Personagem(n, pv, f, d, el), tipoInimigo(t), recompensaXP(xp) {}

    int atacar(Personagem& alvo) override {
        int danoBase = forca;
        int danoFinal = alvo.reduzirDanoPelaDefesa(danoBase);
        cout << ">> " << nome << " ataca voce causando " << danoFinal << " de dano!\n";
        alvo.receberDano(danoFinal);
        return danoFinal;
    }
};

#endif