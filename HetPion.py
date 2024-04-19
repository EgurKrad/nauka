import random


def show(lista):
    # Funkcja pokazująca planszę

    for x in lista:
        print("\n", end='')
        for y in x:
            if y == 0:
                print('o ', end='')
            if y == 1:
                print('h ', end='')
            if y == 2:
                print('H ', end='')
            if y == 3:
                print('P ', end='')
    print("\n")


def pusto(n, m, lista):
    # Funkcja sprawdzająca czy miejsce jest puste
    # n - wiersz, m - kolumna
    # return - czy miejsce jest puste
    if lista[n][m] == 0:
        return True
    return False


def los():
    # Funkcja wybierająca losowo miejsce na planszy
    # return n, m - wiersz i kolumna
    n = random.randint(0, 7)
    m = random.randint(0, 7)
    return n, m


def hetman(lista):
    # Funkcja pokazująca gdzie są hetmani
    # list - nasza plansza
    # return wynik - lista pełna dwuelementowych list, z wierszem i kolumną hetmana
    wynik = []
    for i in range(0, 8):
        for m in range(0, 8):
            if lista[i][m] == 1 or lista[i][m] == 2:
                wynik.append([i, m])
    return wynik


def bije(x, y, lista):
    # Funkcja która sprawdza czy dany hetman bije i zmienia jego status
    # x, y - współrzędne hetmana, lista - plansza
    # return True False - czy dany hetman bije
    a, b, c, d, e, f, g, h = 0, 0, 0, 0, 0, 0, 0, 0
    for i in range(1, 8):
        if x + i < 8 and y + i < 8:
            if a == 0 and lista[x + i][y + i] == 3:
                return True
            elif a == 0 and (lista[x + i][y + i] == 1 or lista[x + i][y + i] == 2):
                a = 1

        if x + i < 8 and y - i > -1:
            if b == 0 and lista[x + i][y - i] == 3:
                return True
            elif b == 0 and (lista[x + i][y - i] == 1 or lista[x + i][y - i] == 2):
                b = 1

        if x - i > -1 and y + i < 8:
            if c == 0 and lista[x - i][y + i] == 3:
                return True
            elif c == 0 and (lista[x - i][y + i] == 1 or lista[x - i][y + i] == 2):
                c = 1

        if x - i > -1 and y - i > -1:
            if d == 0 and lista[x - i][y - i] == 3:
                return True
            elif d == 0 and (lista[x - i][y - i] == 1 or lista[x - i][y - i] == 2):
                d = 1

        if x + i < 8:
            if e == 0 and lista[x + i][y] == 3:
                return True
            elif e == 0 and (lista[x + i][y] == 1 or lista[x + i][y] == 2):
                e = 1

        if x - i > -1:
            if f == 0 and lista[x - i][y] == 3:
                return True
            elif f == 0 and (lista[x - i][y] == 1 or lista[x - i][y] == 2):
                f = 1

        if y + i < 8:
            if g == 0 and lista[x][y + i] == 3:
                return True
            elif g == 0 and (lista[x][y + i] == 1 or lista[x][y + i] == 2):
                g = 1
#               print(x, y, "prawo", x, y + i)

        if y - i > -1:
            if h == 0 and lista[x][y - i] == 3:
                return True
            elif h == 0 and (lista[x][y - i] == 1 or lista[x][y - i] == 2):
                h = 1
#               print(x, y, "lewo", x, y - i)
    return False


def check(lista1, lista2):
    # funkcja sprawdzająca czy pionek będzie bity i zmieniająca hetmana
    # lista1 - lista ze współrzędnymi hetmanów, lista2 - plansza
    # return - True False - czy będzie bity?
    # return lista3 - nowa plansza
    lista3 = lista2
    b = 0
    for a in lista1:
        if bije(a[0], a[1], lista2):
            b = 1
            lista3[a[0]][a[1]] = 2
        else:
            lista3[a[0]][a[1]] = 1
    if b == 1:
        print("Pionek jest bity")
        return True, lista3
    print("Pionek nie jest bity")
    return False, lista3


if __name__ == "__main__":
    plansza = [[0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0],
               [0, 0, 0, 0, 0, 0, 0, 0]]

    show(plansza)

    het = int(input("Podaj liczbę hetmanów"))
    if het < 1 or het > 5:
        print("Zła liczba hetmanów")
    else:
        for ah in range(0, het):
            miejsceh = los()
            if pusto(miejsceh[0], miejsceh[1], plansza):
                plansza[miejsceh[0]][miejsceh[1]] = 1
            else:
                ah -= 1

    # print("Losowanie pionka")

    kr = 1
    while kr > 0:
        miejscep = los()
        if pusto(miejscep[0], miejscep[1], plansza):
            plansza[miejscep[0]][miejscep[1]] = 3
            kr = 0

#    show(plansza)
#    print("Hetmani", hetman(plansza))
    nowe = check(hetman(plansza), plansza)
    plansza = nowe[1]

    dzialanie = 3
    while 4 > dzialanie > 0:
        show(plansza)
        print('Wpisz 1 aby zmienić pozycję pionka')
        print('Wpisz 2 aby usunąć hetmana')
        print('Wpisz 3 aby ponownie sprawdzić bicie')
        dzialanie = int(input('Wpisz inną liczbę żeby zakończyć program'))

        if dzialanie == 1:
            plansza[miejscep[0]][miejscep[1]] = 0
            kr = 1
            while kr > 0:
                miejscep = los()
                if pusto(miejscep[0], miejscep[1], plansza):
                    plansza[miejscep[0]][miejscep[1]] = 3
                    kr = 0

        if dzialanie == 2:
            usw, usk = map(int, input("Podaj numer wiersza i kolumny").split())
            if (9 > usw > 0 and 9 > usk > 0) and (plansza[usw - 1][usk - 1] == 1 or plansza[usw - 1][usk - 1] == 2):
                plansza[usw - 1][usk - 1] = 0
            else:
                print('Tutaj nie ma hetmana!')

        if dzialanie == 3:
            nowe = check(hetman(plansza), plansza)
            plansza = nowe[1]
