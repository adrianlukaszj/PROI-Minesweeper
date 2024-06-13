# Projekt Minesweeper

**Autorzy:** *Mateusz Daszewski 327336, Jędrych Adrian 331382, Gołębiewski Aleksander 331378*

**Opis projektu:**

Gra minesweeper na terminale linuxowe z użyciem biblioteki ncurses. Posiada pokolorowane pola i możliwość utworzenia planszy o własnym rozmiarze.

**Sposób uruchomienia:**

Kompilacja z użyciem cmake, wymagana biblioteka ncurses (https://www.cyberciti.biz/faq/linux-install-ncurses-library-headers-on-debian-ubuntu-centos-fedora/)
Uruchomienie zalecane w okienkowym terminalu(lepsza obsługa kolorów).

**Sposób korzystania:**

Klawisz Q służy zawsze do wyjścia z programu/gry
Poruszanie z użyciem strzałek lub wasd
F - postawienie/usunięcie flagi
Spacja/Enter - kliknięcie pola

**Plik draw:**

Zawiera funkcje obsługujące wyświetlanie gry na terminal jak i menu startowego i opcji

**Plik board:**

Klasa Board generuje i przechowuje dane planszy - ułożenie min, oznaczenie pól odpowiednią cyfrą itp.

**Plik game:**

Klasa Game interpretuje i przechowuje działania gracza, odkrywa odpowiednie pola, stawia flagi.
Komunikuje się z draw na zasadzie: draw odczytuje input gracza i przekazuje go do klasy Game która ten input interpretuje i odpowiednio aktualizuje plansze gry.