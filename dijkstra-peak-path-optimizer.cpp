#include <iostream>
#include <cstdio>

#define DUZO 1000000000

using namespace std;

struct wyciag {
    int startX, startY;
    int celX, celY;
    int czas;
    int odjazd;
};

struct Element {
    int x, y;
    int czas;
};

struct WyciagList {
    wyciag* w;
    WyciagList* next;
};

void dodaj_do_kopca(Element* heap, int& rozmiar, const Element& e) {
    int i = ++rozmiar;
    while (i > 1 && e.czas < heap[i / 2].czas) {
        heap[i] = heap[i / 2];
        i /= 2;
    }
    heap[i] = e;
}

Element wyjmij_min(Element* heap, int& rozmiar) {
    Element minEl = heap[1];
    Element last = heap[rozmiar--];
    int i = 1, child;

    while ((child = 2 * i) <= rozmiar) {
        if (child + 1 <= rozmiar && heap[child + 1].czas < heap[child].czas) child++;
        if (last.czas <= heap[child].czas) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;

    return minEl;
}


int oblicz_czas(int A, int B) {
    return (A > B) ? (A - B + 1) : 1;
}

void policz_wyciagi(int x, int y, int teraz, int** czas, WyciagList** wyciag_mapa, int wys, int szer, Element* heap, int& rozmiar) {
    int pos = x * wys + y;
    WyciagList* current = wyciag_mapa[pos];

    while (current != nullptr) {
        wyciag* w = current->w;
        int przyjazd;

        if (w->odjazd == 0) {
            if (teraz != 0) {
                current = current->next;
                continue;
            }
            przyjazd = w->czas;
        }
        else {
            int kiedy_odjazd = ((teraz + w->odjazd - 1) / w->odjazd) * w->odjazd;
            przyjazd = kiedy_odjazd + w->czas;
        }

        int nowyX = w->celX;
        int nowyY = w->celY;

        if (nowyX >= 0 && nowyY >= 0 && nowyX < szer && nowyY < wys && przyjazd < czas[nowyY][nowyX]) {
            czas[nowyY][nowyX] = przyjazd;
            dodaj_do_kopca(heap, rozmiar, { nowyX, nowyY, przyjazd });
        }
        current = current->next;
    }
}

int znajdz_najszybsza_droge(int** mapa, int szer, int wys, int startX, int startY, int celX, int celY, WyciagList** wyciag_mapa) {
    int** czas = new int* [wys];
    for (int i = 0; i < wys; i++) {
        czas[i] = new int[szer];
        fill(czas[i], czas[i] + szer, DUZO);
    }

    Element* heap = new Element[szer * wys + 10];
    int rozmiar_kopca = 0;

    czas[startY][startX] = 0;
    dodaj_do_kopca(heap, rozmiar_kopca, { startX, startY, 0 });

    int dx[] = { 1, -1, 0, 0 };
    int dy[] = { 0, 0, 1, -1 };

    while (rozmiar_kopca > 0) {
        Element akt = wyjmij_min(heap, rozmiar_kopca);
        if (akt.x == celX && akt.y == celY) break;
        if (akt.czas > czas[akt.y][akt.x]) continue;
        int x = akt.x, y = akt.y;
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i], ny = y + dy[i];
            if (nx < 0 || ny < 0 || nx >= szer || ny >= wys) continue;

            int nowy_czas = akt.czas + oblicz_czas(mapa[ny][nx], mapa[y][x]);
            if (nowy_czas < czas[ny][nx]) {
                czas[ny][nx] = nowy_czas;
                dodaj_do_kopca(heap, rozmiar_kopca, { nx, ny, nowy_czas });
            }
        }
        policz_wyciagi(x, y, akt.czas, czas, wyciag_mapa, wys, szer, heap, rozmiar_kopca);
    }

    int wynik = czas[celY][celX];

    for (int i = 0; i < wys; i++) delete[] czas[i];
    delete[] czas;
    delete[] heap;

    return wynik;
}

int main() {
    int szer, wys, startX, startY, celX, celY, ile_wyc;
    scanf("%d %d %d %d %d %d %d", &szer, &wys, &startX, &startY, &celX, &celY, &ile_wyc);

    WyciagList** wyciag_mapa = new WyciagList * [szer * wys]();
    wyciag* wyciagi = new wyciag[ile_wyc];
    for (int i = 0; i < ile_wyc; i++) {
        scanf("%d %d %d %d %d %d", &wyciagi[i].startX, &wyciagi[i].startY, &wyciagi[i].celX, &wyciagi[i].celY, &wyciagi[i].czas, &wyciagi[i].odjazd);
        int pos = wyciagi[i].startX * wys + wyciagi[i].startY;
        WyciagList* mapa = new WyciagList;
        mapa->w = &wyciagi[i];
        mapa->next = wyciag_mapa[pos];
        wyciag_mapa[pos] = mapa;
    }

    int** mapa = new int* [wys];
    for (int i = 0; i < wys; i++) {
        mapa[i] = new int[szer];
        for (int j = 0; j < szer; j++) {
            scanf("%d", &mapa[i][j]);
        }
    }

    int wynik = znajdz_najszybsza_droge(mapa, szer, wys, startX, startY, celX, celY, wyciag_mapa);
    printf("%d\n", wynik);
    for (int i = 0; i < szer * wys; i++) {
        WyciagList* current = wyciag_mapa[i];
        while (current != nullptr) {
            WyciagList* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] wyciag_mapa;
    delete[] wyciagi;
    for (int i = 0; i < wys; i++) delete[] mapa[i];
    delete[] mapa;

    return 0;
}