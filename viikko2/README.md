# Viikko 2: Arvauspeli oliopohjaisesti

## Tehtävä

Toteuta arvauspeli oliopohjaisesti alla olevan luokkakaavion mukaisena `Game`-luokkana.

![Game-luokan luokkakaavio](luokkakaavio.png)

Muistutus `-` = private, `+` = public.

- Konstruktori `Game()` alustaa jäsenmuuttujat nollaksi.
- `setMaxNumber(int maxN)` asettaa maksimin jäsenmuuttujaan `maxNumber`.
- `createRandomNumber()` arpoo arvattavan luvun väliltä `1`–`maxNumber` jäsenmuuttujaan `randomNumber`.
- `play()` pelaa pelin:
  - Jos `maxNumber` on pienempi kuin 2, peliä ei voi pelata: funktio palauttaa heti `false`
    eikä tulosta mitään.
  - Muuten se arpoo luvun kutsumalla `createRandomNumber()` ja kysyy arvauksia, kunnes pelaaja arvaa oikein. Silloin funktio palauttaa `true`.
- `getResult()` palauttaa kuinka monella arvauksella oikea luku löytyi.

Luokan esittely kirjoitetaan otsikkotiedostoon `Game.h` ja toteutus tiedostoon `Game.cpp`.

## Pelin pelaaminen

Kun luokan toteutus on (ainakin osittain) tehty, täydennä `main.cpp`, jonka `main()`-funktiossa pitäisi luoda `Game`-olio, asettaa maksimiarvoksi 20, ajaa peli ja tulostaa arvausten määrä `getResult()`-funktiolla. Jos `play()` palauttaa `false`, tulosta jokin virheilmoitus.

Esimerkki. Kun oikea luku on 5 ja pelaaja arvaa 3, 7 ja 5:

```
Anna arvaus 1-20
3
Liian pieni
Anna arvaus 1-20
7
Liian suuri
Anna arvaus 1-20
5
Oikea vastaus!
Arvauksia: 3
```

Luvut `3`, `7` ja `5` ovat pelaajan syötteitä. Kehote `Anna arvaus 1-20` päättyy rivinvaihtoon (`endl`), joten syöte tulee omalle rivilleen.

Rivin `Arvauksia: 3` tulostaa `main()`, ja sen sanamuodon saat valita itse. Muut rivit tulostaa `Game`-luokka. Testit vertaavat niitä esimerkkiin **merkki merkiltä**, joten kopioi tulostus tarkasti.

 *ℹ️ Hox! Usein koodaus on hankalampaa ja virheitä syntyy enemmän, jos yrittää kirjoittaa koko ohjelman kerralla! Toteuta ohjelma aina vaihe vaiheelta toiminnallisuus kerrallaan, testaa toiminnallisuus ja vasta sitten siirry seuraavaan toiminnallisuuteen.*

## Tiedostot

| Tiedosto | Kuka muokkaa |
|---|---|
| `Game.h`, `Game.cpp`, `main.cpp` | Kirjoita ratkaisusi näihin |
| Muut tiedostot | **Älä muokkaa**, opettajan tiedostoja |

Tiedostot ovat aluksi lähes tyhjiä, `main()`-funktio tulostaa vain viestin ettei ohjelma tee mitään.

## Testaus Qt Creatorilla

Testit tarkistavat vain `Game`-luokan toiminnallisuuden. Kooditiedostoa `main.cpp` ei testata.

Pelin ajaminen: peli lukee arvaukset näppäimistöltä (`cin`), joten aja se terminaalissa:
*Projects → Run → Run in terminal* (ruksi päälle). Muuten ohjelma näyttäisi ikään kuin jäävän jumiin, kun se odottaa syötettä.

Testityökalu: *Tools → Tests → Run All Tests*:
- Jos peli ei käynnisty, koska testien kääntäminen epäonnistuu: valitse
  *Edit → Preferences → Build & Run → General → Build before deploying:*
  **Build Only the Application to Be Run**.
- Tyypillisiä syitä testien kääntövirheisiin:
  Tiedostot `Game.cpp` ja `Game.h` ovat kesken tai puutteellisia. Puuttuva tai väärän muotoinen jäsenfunktio ei estä testien kääntymistä, vaan testiajo kertoo siitä.

*ℹ️ Kun Qt Creatorin testit menevät läpi, muista palauttaa koodisi GitHubiin.*