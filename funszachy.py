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


def check(n, m):
    # Funkcja sprawdzająca czy miejsce jest puste
    # n - wiersz, m - kolumna
    # return - czy miejsce jest puste
    if plansza[n][m] == 0:
        return True
    return False


def los():
    # Funkcja wybierająca losowo miejsce na planszy
    # return n, m - wiersz i kolumna
    n = random.randint(0, 7)
    m = random.randint(0, 7)
    return n, m


show(plansza)

miejsce = los()

if check(miejsce[0], miejsce[1]):
    plansza[miejsce[0]][miejsce[1]] = 1


# Jeśli chcemy sami podać miejsca dla hetmanów
'''
het = int(input("Podaj liczbę hetmanów"))
if het < 1 or het > 5:
    print("Zła liczba hetmanów")
else:
    for i in range(0, het):
        a, b = map(int, input("Podaj numer wiersza i kolumny gdzie dasz hetmana").split())
        if 9 > a > 0 and 9 > b > 0:
            if check(a - 1, b - 1):
                plansza[a-1][b-1] = 1
                show(plansza)
            else:
                print("To miejsce jest już zajęte")
        else:
            print("Hetman spadł z planszy")

print("Losowanie pionka")
# generowanie losowej liczby
c = 1
while c > 0:
    a = random.randint(0, 7)
    b = random.randint(0, 7)
    if check(a, b):
        plansza[a][b] = 2
        c = 0
'''

show(plansza)
