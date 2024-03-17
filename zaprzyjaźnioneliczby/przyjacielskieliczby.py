start = 1
koniec = 3000
# suma dzielników zera to nieskończoność, ale jebnę coś takiego
lista = [-1]
for x in range(1, start):
    lista.append(0)

# print(lista)
for x in range(start, koniec):

    a = 0
#    print('X = ', x)
    for dzielnik in range(1, x):
        if x % dzielnik == 0:
            a += dzielnik
#    print('A = ', a)
    lista.insert(x, a)
# Jeśli lista(m) = n i lista(n) = m to m i n są parą liczb zaprzyjaźnionych
for x in range(start, koniec):
    if lista[x] < koniec and not lista[x] == x:
        if lista[lista[x]] == x:
            print('Przyjaciele: ', x, ' ', lista[x])
            lista[x] = -1
# print(lista)
