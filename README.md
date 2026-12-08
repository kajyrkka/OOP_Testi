# Olio-ohjelmointi: viikkotehtävät

Tämä repo sisältää kurssin viikkotehtävät, kukin omassa kansiossaan (`viikko1/`, `viikko2/`, ...).
Uusi tehtävä ilmestyy tänne viikoittain luennoille.

Teet kaikki tehtävät **yhteen omaan repoosi**, jonka luot kurssin alussa kerran ja yhdistät sen opettajan tehtävärepoon. Uudet tehtävät haet omaan repoosi aina luennon jälkeen.

## 1. Kerran kurssin alussa: oma repo

1. Luo GitHubissa uusi repo: **New repository**
   - **Repository name:** `oop_tehtavat` tai oma vastaava
   - **Description:** "Olio-ohjelmoinnin viikkotehtävät" tai vastaava
   - **Visibility:** **Public** tai **Private**
   - **Start with template:** Ei
   - **Älä** valitse *Add a README*, *.gitignore* tai *license*: repon pitää olla täysin tyhjä.
2. Jos valitsit **Private**: Tee asetus *Settings → Collaborators → Add people →* 
   - O-ryhmä: `t33bu` ja `pmustone25`
   - L-ryhmä: `kajyrkka`

   Muutoin opettaja ei näe tehtäviäsi eikä niitä voida arvioida!

3. Seuraavaksi kloonaa **opettajan** repo koneellesi. Ensin käynnistä komentotulkki siinä kansiossa johon haluat kurssin tiedostot (Windowsissa cmd tai PowerShell, Macissa Terminal) ja kirjoita:

   ```bash
   git clone https://github.com/t33bu/oop_tehtavat.git
   cd oop_tehtavat
   ```

4. Sitten aja käyttöönottoskripti samassa kansiossa:
   - **Windows:** `.\setup-windows.cmd` tai tuplaklikkaa tiedostoa.
   - **Mac:** `bash setup-mac.sh`. Älä käynnistä skriptiä muulla tavoin.

     **Macilla ennen skriptiä:** Macin git ei osaa kirjautua GitHubiin selaimella, eikä GitHub
     hyväksy tavallista salasanaa. Asenna siksi ensin kirjautumisapuri jommallakummalla tavalla:
     - `brew install --cask git-credential-manager` (vaatii [Homebrew](https://brew.sh)-asennuksen), tai
     - `brew install gh` ja sitten `gh auth login` (valitse *GitHub.com → HTTPS → Login with a web browser*).

   Skripti kysyy GitHub-tunnuksesi (ja nimesi ja sähköpostisi, jos ei ole tiedossa),
   ja oman repon nimen  (jos `oop_tehtavat` paina vain Enter), yhdistää kansion omaan repoosi  ja tallentaa sinne tiedostot. Tätä tehdessä Git saattaa pyytää kirjautumaan GitHubiin.

   Jos jokin menee pieleen, skripti kertoo mitä tarkistaa; korjaa ja aja uudelleen.

   Tarkista komennolla `git remote -v` että sinulla on kaksi etärepoa GitHubissa:
   - `origin` = **oma** repo, jonne aina talletat työsi
   - `upstream` = **opettajan** repo, josta aina haet uuden tehtävän

## 2. Joka viikko: hae uusi tehtävä

Tallenna ensin varalta muutokset omalta koneeltasi:

```bash
git add .
git commit -m "kuvaus koodimuutoksista"
```

Ja hae sitten uusi tehtävä opettajan GitHubista:

```bash
git pull
git push
```

Yllä `git pull` hakee opettajan repon muutokset ja yhdistää (merge) ne omaan työhösi.
Uusi kansio, esim. `viikko2/`, ilmestyy omaan repoosi.

`git status` sanoo jatkossa esim. *Your branch is ahead of 'upstream/main' by x commits*.
Se on normaalia: se vertaa työtäsi opettajan repoon.

## 3. Tehtävän tekeminen

1. Avaa Qt Creatorissa tehtävän kansiosta tiedosto `CMakeLists.txt`, esim. `viikko1/CMakeLists.txt` (*File → Open File or Project*). Jokainen viikko on oma projektinsa.

   **Tee kerran Qt Creatorissa:** *Edit → Preferences → Build & Run → General →
   Build before deploying:* **Build Only the Application to Be Run**.
   Silloin ohjelman ajaminen (Ctrl+R) kääntää vain ohjelman, ei testejä, ja voit kokeilla ohjelmaasi
   jo ennen kuin testit kääntyvät. Testit käännetään, kun ajat ne (*Run All Tests*).
2. Tehtävänanto on kansion `README.md`-tiedostossa.
3. Kirjoita ratkaisusi niihin tiedostoihin, jotka tehtävänannossa mainitaan.
4. **Älä muokkaa** opettajan tiedostoja:
   - minkään viikon `tests/`-kansiota, `CMakeLists.txt`- tai `README.md`-tiedostoa
   - kansiota `.github/` tai juuren tiedostoja `README.md`, `.gitignore`, `.gitattributes` tai setup-skriptejä. 

   Arvioinnissa käytetään aina opettajan versioita näistä, mutta muokkaaminen voi aiheuttaa ongelmia GitHubin kanssa, kun haet seuraavan tehtävän.
5. Testaa Qt Creatorissa: *Tools → Tests → Run All Tests*.
6. Tallenna työsi GitHubiin säännöllisesti:

   ```bash
   git add .
   git commit -m "viikko1: kuvaus muutoksista"
   git push
   ```

7. Jokaisella pushilla GitHub ajaa automaattisesti koodille testit. Repon **Actions**-välilehdellä näet joka viikolle oman rivin: vihreä ✔ = testit menivät läpi, punainen ✘ = eivät. Testit haetaan aina opettajan reposta, joten tulos on sama
   kuin arvioinnissa (opettajalla voi lisäksi olla piilotettuja testejä). **TODO teemu: tämä rivi ehkä pois?**

## 4. Palautus

Ilmoita Moodleen **kerran kurssin alussa** oman repon osoite, esim.
`https://github.com/<tunnus>/oop_tehtavat`.

Muuta palautettavaa ei ole: Kurssilla arvioidaan se mitä omassa repossasi on `main`-haarassa tehtävän deadlinen päättyessä. Muista siis pushata ajoissa!

## 5. Ongelmatilanteita

| Tilanne | Ratkaisu |
|---|---|
| `git pull` sanoo *Your local changes would be overwritten* | Tee ensin `git add .` ja `git commit -m "viesti"`, sitten pull uudelleen. |
| `git pull` sanoo *CONFLICT* | Olet muokannut opettajan tiedostoa. Peru yhdistäminen: `git merge --abort` ja kysy opettajalta. |
| `git push` sanoo *rejected* | Aja ensin `git pull origin main`, sitten `git push`. |
| `fatal: Need to specify how to reconcile divergent branches` | Aja käyttöönottoskripti uudelleen (se korjaa asetukset), ja sitten pull uudelleen. |
| `git pull` ei tuo uutta tehtävää | Aja käyttöönottoskripti uudelleen (se korjaa asetukset), tai hae suoraan: `git pull upstream main`. |
| Liikaa sähköposteja epäonnistuneista ajoista | GitHubissa: profiilikuva → *Settings → Notifications → System → Actions*: poista sähköposti-ilmoitukset käytöstä. Tulokset näkyvät edelleen *Actions*-välilehdellä. |
