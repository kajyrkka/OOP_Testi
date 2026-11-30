# Viikko 2: Arvauspeli oliopohjaisesti

## Tehtävä

Toteuta arvauspeli oliopohjaisesti alla olevan luokkakaavion mukaisena luokkana `Game`.

![Game-luokan luokkakaavio](luokkakaavio.png)

`-` = private, `+` = public.

- Konstruktorissa annetaan parametrina maksimiarvo `maxNumber`. Konstruktori alustaa jäsenmuuttujat
  ja tulostaa `CONSTRUCTOR: <maxNumber>`. Destruktori tulostaa `DESTRUCTOR`.
- `createRandomNumber()` arpoo arvattavan luvun väliltä `1`–`maxNumber` jäsenmuuttujaan `randomNumber`.
- `play()` arpoo ensin luvun kutsumalla `createRandomNumber()`, ja kysyy sitten arvauksia,
  kunnes pelaaja arvaa oikein. Pelaajan arvaus on `play()`-funktion paikallinen muuttuja.
- `getResult()` palauttaa, kuinka monella arvauksella oikea luku löytyi.
- Luokan esittely kirjoitetaan otsikkotiedostoon `Game.h` ja toteutus tiedostoon `Game.cpp`.
- Tee lopuksi `main.cpp`, jonka `main()`-funktiossa luodaan `Game`-olio (maksimiarvo 10), ajetaan peli
  ja tulostetaan arvausten määrä `getResult()`-funktion avulla.

## Esimerkkitulostus

Kun oikea luku on 5 ja pelaaja arvaa 3, 7 ja 5:

```
CONSTRUCTOR: 10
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
ja `getResult()`-funktion paluuarvon. `main.cpp`:tä ei testata.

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
  konstruktori ei ole muotoa `Game(int)`, `play()`, `createRandomNumber()` tai `getResult()` puuttuu
  tai on eri niminen, tai `main()` on kirjoitettu tiedostoon `Game.cpp` eikä `main.cpp`.
- GitHubissa testit ajetaan jokaisella pushilla: **Actions**-välilehti → *viikko2*.
