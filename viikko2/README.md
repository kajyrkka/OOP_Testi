# Viikko 2: Arvauspeli oliopohjaisesti

## Tehtävä

Toteuta arvauspeli oliopohjaisesti alla olevan luokkakaavion mukaisena luokkana `Game`.

![Game-luokan luokkakaavio](luokkakaavio.png)

`-` = private, `+` = public.

- Konstruktorissa annetaan parametrina maksimiarvo. Peli arpoo arvattavan luvun väliltä `1`–`maxNumber`.
- Peli toteutetaan jäsenfunktioon `play()`. Se kysyy arvauksia, kunnes pelaaja arvaa oikein.
- `getRandomNumber()` palauttaa arvottavan (oikean) luvun.
- `getResult()` palauttaa, kuinka monella arvauksella oikea luku löytyi.
- Lisää peliin debug-tietoa: konstruktori ja destruktori tulostavat, mitä niissä tapahtuu.
- Luokan esittely kirjoitetaan otsikkotiedostoon `Game.h` ja toteutus tiedostoon `Game.cpp`.
- Tee lopuksi `main.cpp`, jonka `main()`-funktiossa luodaan `Game`-olio (maksimiarvo 10) ja ajetaan peli.
  Pelin jälkeen `main()` tulostaa tuloksen (rivi *You quessed the right answer...*) käyttäen
  jäsenfunktioita `getRandomNumber()` ja `getResult()`.

## Esimerkkitulostus

Kun oikea luku on 5 ja pelaaja arvaa 3, 7 ja 5:

```
GAME CONSTRUCTOR: object initialized with 10 as a maximum value
Give your guess between 1-10
Your guess is too small
Give your guess between 1-10
Your guess is too big
Give your guess between 1-10
Your quess is right = 5
You quessed the right answer = 5 with 3 quesses
GAME DESTRUCTOR: object cleared from stack memory
```

Rivin *You quessed the right answer...* tulostaa `main()`, muut rivit `Game`-luokka.
Testit vertaavat `Game`-luokan tulostusta tähän **merkki merkiltä**, joten kopioi tekstit tarkasti,
myös kirjoitusvirheet ("quess"). Lisäksi testit tarkistavat `getRandomNumber()`- ja `getResult()`-paluuarvot.

## Tiedostot

| Tiedosto | Kuka muokkaa |
|---|---|
| `Game.h`, `Game.cpp`, `main.cpp` | **Sinä**: kirjoita ratkaisusi näihin |
| `CMakeLists.txt`, `tests/`, `README.md` | Opettaja: **älä muokkaa** |

Tiedostot ovat aluksi lähes tyhjiä, joten projekti ei käänny ennen kuin olet kirjoittanut `Game`-luokan
ja `main()`-funktion.

## Testaus

- Avaa Qt Creatorissa `viikko2/CMakeLists.txt`.
- Pelaa: aja `arvauspeli`-ohjelma (*Projects → Run → Run in terminal* päälle, jotta voit syöttää arvauksia).
- Testit: *Tools → Tests → Run All Tests*.
- Jos peli ei käynnisty, koska testien kääntäminen epäonnistuu: valitse
  *Edit → Preferences → Build & Run → General → Build before deploying:*
  **Build Only the Application to Be Run**. Tyypillisiä syitä testien kääntövirheisiin:
  konstruktori ei ole muotoa `Game(int)`, `play()`, `getRandomNumber()` tai `getResult()` puuttuu tai on eri niminen,
  tai `main()` on kirjoitettu tiedostoon `Game.cpp` eikä `main.cpp`.
- GitHubissa testit ajetaan jokaisella pushilla: **Actions**-välilehti → *viikko2*.
