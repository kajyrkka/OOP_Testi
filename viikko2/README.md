# Viikko 2: Arvauspeli oliopohjaisesti

## Tehtävä

Toteuta arvauspeli oliopohjaisesti alla olevan luokkakaavion mukaisena luokkana `Game`.

![Game-luokan luokkakaavio](luokkakaavio.png)

`-` = private, `+` = public.

- Konstruktori `Game()` alustaa jäsenmuuttujat nollaksi ja tulostaa `CONSTRUCTOR: <maxNumber>`
  (eli `CONSTRUCTOR: 0`). Destruktori tulostaa `DESTRUCTOR`.
- `setMaxNumber(int maxN)` asettaa maksimiarvon `maxNumber`.
- `createRandomNumber()` arpoo arvattavan luvun väliltä `1`–`maxNumber` jäsenmuuttujaan `randomNumber`.
- `play()` pelaa pelin:
  - Jos `maxNumber` on pienempi kuin 2, peliä ei voi pelata: `play()` palauttaa heti `false`
    eikä tulosta mitään.
  - Muuten se arpoo luvun kutsumalla `createRandomNumber()`, kysyy arvauksia, kunnes pelaaja arvaa
    oikein, ja palauttaa `true`. Pelaajan arvaus on `play()`-funktion paikallinen muuttuja.
- `getResult()` palauttaa, kuinka monella arvauksella oikea luku löytyi.
- Luokan esittely kirjoitetaan otsikkotiedostoon `Game.h` ja toteutus tiedostoon `Game.cpp`.
- Tee lopuksi `main.cpp`, jonka `main()`-funktiossa luodaan `Game`-olio, asetetaan maksimiarvoksi 10,
  ajetaan peli ja tulostetaan arvausten määrä `getResult()`-funktion avulla. Jos `play()` palauttaa
  `false`, tulosta virheilmoitus.

## Esimerkkitulostus

Kun oikea luku on 5 ja pelaaja arvaa 3, 7 ja 5:

```
CONSTRUCTOR: 0
Anna arvaus 1-10
Liian pieni
Anna arvaus 1-10
Liian suuri
Anna arvaus 1-10
Oikea vastaus!
Arvauksia: 3
DESTRUCTOR
```

Rivin `Arvauksia: 3` tulostaa `main()`, ja sen sanamuodon saat valita itse. Muut rivit tulostaa
`Game`-luokka, ja testit vertaavat niitä tähän **merkki merkiltä**, joten kopioi tekstit tarkasti.

Testit tarkistavat vain `Game`-luokan: luokkakaavion mukaiset jäsenet, `play()`-funktion tulostuksen
ja paluuarvon (myös liian pienellä maksimiarvolla) sekä `getResult()`-funktion paluuarvon.
`main.cpp`:tä ei testata.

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
  `main()` on kirjoitettu tiedostoon `Game.cpp` eikä `main.cpp`, tai `Game.h` puuttuu tai on kesken.
  (Puuttuva tai väärän muotoinen jäsenfunktio ei estä testien kääntymistä, vaan testi kertoo siitä.)
- GitHubissa testit ajetaan jokaisella pushilla: **Actions**-välilehti → *viikko2*.
