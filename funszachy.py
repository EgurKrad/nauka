import random

plansza = [[0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0],
           [0, 0, 0, 0, 0, 0, 0, 0]]


def show(lista):
    # Funkcja pokazująca planszę

    for x in lista:
        print(x)


show(plansza)
het = int(input("Podaj liczbę hetmanów"))
if het < 1 or het > 5:
    print("Zła liczba hetmanów")
else:
    for i in range(0, het):
        a, b = map(int, input("Podaj numer wiersza i kolumny gdzie dasz hetmana").split())
        if 9 > a > 0 and 9 > b > 0:
            plansza[a-1][b-1] = 1
            show(plansza)
        else:
            print("Hetman spadł z planszy")

# generowanie losowej liczby
print(random.randint(0, 7))
