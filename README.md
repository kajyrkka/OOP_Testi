# Olio-ohjelmointi: viikkotehtävät

Tämä repo sisältää kurssin viikkotehtävät, kukin omassa kansiossaan (`viikko1/`, `viikko2/`, ...).
Uusi tehtävä ilmestyy tänne aina viikon alussa.

Teet kaikki tehtävät **yhteen omaan repoosi**, jonka luot kurssin alussa kerran.
Uudet tehtävät haet omaan repoosi komennolla `git pull --no-edit` (ohje alla).

## 1. Kerran kurssin alussa: oma repo

1. Luo GitHubissa uusi repo: **New repository**
   - **Repository name:** `oop_tehtavat`
   - **Visibility:** **Public** tai **Private**
   - **Älä** valitse *Add a README*, *.gitignore* tai *license*: repon pitää olla täysin tyhjä.
2. Jos valitsit **Private**: *Settings → Collaborators → Add people →* `t33bu`.
   Muuten opettaja ei näe työtäsi eikä sitä voida arvioida.
3. Kloonaa tämä repo koneellesi (terminaalissa, siinä kansiossa johon haluat kurssin tiedostot):
   ```bash
   git clone https://github.com/t33bu/oop_tehtavat.git
   cd oop_tehtavat
   ```
4. Aja käyttöönottoskripti samassa kansiossa:
   - **Windows:** `.\setup-windows.cmd` (tai tuplaklikkaa tiedostoa `setup-windows.cmd` Resurssienhallinnassa)
   - **Mac:** `bash setup-mac.sh`

     **Macilla ennen skriptiä:** Macin git ei osaa kirjautua GitHubiin selaimella, eikä GitHub
     hyväksy tavallista salasanaa. Asenna siksi ensin kirjautumisapuri jommallakummalla tavalla:
     - `brew install --cask git-credential-manager` (vaatii [Homebrew](https://brew.sh)-asennuksen), tai
     - `brew install gh` ja sitten `gh auth login` (valitse *GitHub.com → HTTPS → Login with a web browser*).

   Skripti kysyy GitHub-tunnuksesi (ja nimesi ja sähköpostisi, jos git ei vielä tiedä niitä),
   yhdistää kansion omaan repoosi ja lähettää sinne tiedostot. Git saattaa pyytää kirjautumaan GitHubiin.
   Jos jokin menee pieleen, skripti kertoo mitä tarkistaa; korjaa ja aja se uudelleen.

   Nyt sinulla on kaksi etärepoa:
   - `origin` = **oma** repo GitHubissa. Sinne pushaat työsi.
   - `upstream` = **opettajan** repo. Sieltä haet uudet tehtävät.

   Tarkista komennolla `git remote -v`. Skripti asettaa gitin niin, että `git pull` hakee aina
   opettajan reposta ja `git push` lähettää aina omaan repoosi.

## 2. Joka viikko: hae uusi tehtävä

Tallenna ensin omat muutoksesi (`git add` + `git commit`), ja aja sitten:

```bash
git pull --no-edit
git push
```

`git pull` hakee opettajan repon muutokset ja yhdistää (merge) ne omaan työhösi.
Uusi kansio, esim. `viikko2/`, ilmestyy omaan repoosi.

`git status` sanoo jatkossa esim. *Your branch is ahead of 'upstream/main' by 5 commits*.
Se on normaalia: se vertaa työtäsi opettajan repoon.

## 3. Tehtävän tekeminen

1. Avaa Qt Creatorissa tehtävän kansion `CMakeLists.txt`, esim. `viikko1/CMakeLists.txt`
   (*File → Open File or Project*). Jokainen viikko on oma projektinsa.

   **Tee kerran Qt Creatorissa:** *Edit → Preferences → Build & Run → General →
   Build before deploying:* **Build Only the Application to Be Run**.
   Silloin ohjelman ajaminen (Ctrl+R) kääntää vain ohjelman, ei testejä, ja voit kokeilla ohjelmaasi
   jo ennen kuin testit kääntyvät. Testit käännetään, kun ajat ne (*Run All Tests*).
2. Tehtävänanto on kansion `README.md`-tiedostossa.
3. Kirjoita ratkaisusi niihin tiedostoihin, jotka tehtävänannossa mainitaan.
4. **Älä muokkaa** opettajan tiedostoja:
   - minkään viikon `tests/`-kansiota, `CMakeLists.txt`- tai `README.md`-tiedostoa
   - kansiota `.github/` tai juuren tiedostoja `README.md` ja `.gitignore`

   Arvioinnissa käytetään joka tapauksessa opettajan versioita näistä. Muokkaaminen voi lisäksi
   aiheuttaa konfliktin, kun haet seuraavan tehtävän.
5. Testaa Qt Creatorissa: *Tools → Tests → Run All Tests*.
6. Tallenna työsi GitHubiin säännöllisesti:
   ```bash
   git add .
   git commit -m "viikko1: kuvaus muutoksista"
   git push
   ```
7. GitHub ajaa saman viikon testit jokaisella pushilla. Repon **Actions**-välilehdellä
   näet joka viikolle oman rivin: vihreä ✔ = testit menivät läpi, punainen ✘ = eivät.
   Avaa ajo nähdäksesi yhteenvedon. Testit haetaan aina opettajan reposta, joten tulos on sama
   kuin arvioinnissa (opettajalla voi lisäksi olla piilotettuja testejä).

## 4. Palautus

Ilmoita Moodleen **kerran kurssin alussa** oman repon osoite, esim.
`https://github.com/<tunnus>/oop_tehtavat`.

Muuta palautettavaa ei ole: **arvioidaan se, mitä omassa repossasi on `main`-haarassa
määräajan päättyessä**, ja vain kyseisen viikon kansio. Muista siis pushata ajoissa.

## 5. Ongelmatilanteita

| Tilanne | Ratkaisu |
|---|---|
| `git pull` sanoo *Your local changes would be overwritten* | Tee ensin `git add .` ja `git commit`, sitten pull uudelleen. |
| `git pull` sanoo *CONFLICT* | Olet muokannut opettajan tiedostoa. Peru yhdistäminen: `git merge --abort` ja kysy opettajalta. |
| `git push` sanoo *rejected* | Aja ensin `git pull --no-edit origin main`, sitten `git push`. |
| Avautuu tekstieditori (esim. Vim) | Unohtui `--no-edit`. Vimistä pääsee pois kirjoittamalla `:wq` ja painamalla Enter. |
| `fatal: Need to specify how to reconcile divergent branches` | Aja käyttöönottoskripti uudelleen (se korjaa asetukset), ja sitten pull uudelleen. |
| `git pull` ei tuo uutta tehtävää | Aja käyttöönottoskripti uudelleen (se korjaa asetukset), tai hae suoraan: `git pull --no-edit upstream main`. |
| Liikaa sähköposteja epäonnistuneista ajoista | GitHubissa: profiilikuva → *Settings → Notifications → System → Actions*: poista sähköposti-ilmoitukset käytöstä. Tulokset näkyvät edelleen *Actions*-välilehdellä. |
