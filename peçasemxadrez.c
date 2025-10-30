# Representação de um tabuleiro de xadrez e movimentação básica de peças

class Peca:
    def __init__(self, cor):
        self.cor = cor  # 'branca' ou 'preta'

    def movimentos_possiveis(self, posicao, tabuleiro):
        raise NotImplementedError("Implementar nas subclasses")


class Peao(Peca):
    def movimentos_possiveis(self, posicao, tabuleiro):
        movimentos = []
        linha, coluna = posicao
        direcao = -1 if self.cor == 'branca' else 1
        nova_linha = linha + direcao

        # Movimento para frente
        if 0 <= nova_linha < 8 and tabuleiro[nova_linha][coluna] is None:
            movimentos.append((nova_linha, coluna))

        # Captura diagonal
        for delta_col in [-1, 1]:
            nova_coluna = coluna + delta_col
            if 0 <= nova_coluna < 8 and 0 <= nova_linha < 8:
                alvo = tabuleiro[nova_linha][nova_coluna]
                if alvo and alvo.cor != self.cor:
                    movimentos.append((nova_linha, nova_coluna))
        return movimentos


class Torre(Peca):
    def movimentos_possiveis(self, posicao, tabuleiro):
        movimentos = []
        linha, coluna = posicao
        direcoes = [(1,0), (-1,0), (0,1), (0,-1)]

        for d_l, d_c in direcoes:
            l, c = linha + d_l, coluna + d_c
            while 0 <= l < 8 and 0 <= c < 8:
                if tabuleiro[l][c] is None:
                    movimentos.append((l, c))
                elif tabuleiro[l][c].cor != self.cor:
                    movimentos.append((l, c))
                    break
                else:
                    break
                l += d_l
                c += d_c
        return movimentos


class Bispo(Peca):
    def movimentos_possiveis(self, posicao, tabuleiro):
        movimentos = []
        linha, coluna = posicao
        direcoes = [(1,1), (1,-1), (-1,1), (-1,-1)]

        for d_l, d_c in direcoes:
            l, c = linha + d_l, coluna + d_c
            while 0 <= l < 8 and 0 <= c < 8:
                if tabuleiro[l][c] is None:
                    movimentos.append((l, c))
                elif tabuleiro[l][c].cor != self.cor:
                    movimentos.append((l, c))
                    break
                else:
                    break
                l += d_l
                c += d_c
        return movimentos


class Cavalo(Peca):
    def movimentos_possiveis(self, posicao, tabuleiro):
        movimentos = []
        linha, coluna = posicao
        deslocamentos = [(2,1), (2,-1), (-2,1), (-2,-1),
                         (1,2), (1,-2), (-1,2), (-1,-2)]
        for d_l, d_c in deslocamentos:
            l, c = linha + d_l, coluna + d_c
            if 0 <= l < 8 and 0 <= c < 8:
                alvo = tabuleiro[l][c]
                if alvo is None or alvo.cor != self.cor:
                    movimentos.append((l, c))
        return movimentos


class Rainha(Torre, Bispo):
    def movimentos_possiveis(self, posicao, tabuleiro):
        # Combina os movimentos de torre e bispo
        return list(set(
            Torre.movimentos_possiveis(self, posicao, tabuleiro) +
            Bispo.movimentos_possiveis(self, posicao, tabuleiro)
        ))


class Rei(Peca):
    def movimentos_possiveis(self, posicao, tabuleiro):
        movimentos = []
        linha, coluna = posicao
        for d_l in [-1, 0, 1]:
            for d_c in [-1, 0, 1]:
                if d_l == 0 and d_c == 0:
                    continue
                l, c = linha + d_l, coluna + d_c
                if 0 <= l < 8 and 0 <= c < 8:
                    alvo = tabuleiro[l][c]
                    if alvo is None or alvo.cor != self.cor:
                        movimentos.append((l, c))
        return movimentos


# Função para exibir o tabuleiro
def mostrar_tabuleiro(tabuleiro):
    for linha in tabuleiro:
        print(["." if p is None else p.__class__.__name__[0] for p in linha])
    print()


# Exemplo de uso
tabuleiro = [[None for _ in range(8)] for _ in range(8)]
tabuleiro[6][4] = Peao('branca')
tabuleiro[0][0] = Torre('preta')
tabuleiro[7][3] = Rainha('branca')

mostrar_tabuleiro(tabuleiro)

pos = (6, 4)
peca = tabuleiro[pos[0]][pos[1]]
movs = peca.movimentos_possiveis(pos, tabuleiro)
print(f"Movimentos possíveis do Peão em {pos}: {movs}")
