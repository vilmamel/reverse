Project 1: Warmup to C and Unix Programming

Tämä projekti on tehty osana Käyttöjärjestelmät ja systeemiohjelmointi -kurssia. 
Työssä toteutettiin C-kielinen reverse-ohjelma, joka lukee tekstitiedoston sisällön ja tulostaa sen rivit käänteisessä järjestyksessä.

Ohjelma on toteutettu ja testattu Linux-ympäristössä Ubuntu-virtuaalikoneella. 

Ohjelma käännetään GCC-kääntäjällä seuraavalla komennolla: 
gcc -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L reverse.c -o reverse

Ohjelman suorittaminen onnistuu esimerkiksi seuraavalla komennolla
./reverse input.txt output.txt

Komennossa input.txt on luettava syötetiedosto ja output.txt on tiedosto johon ohjelman tuloste tallennetaan.

Testaus

Ohjelman toimintaa testattiin Ubuntu-ympäristössä seuraavilla syötetiedostoilla:
- input.txt = tavallinen tekstitiedosto
- empty.txt = tyhjä tiedosto
- long.txt = suuri syötetiedosto
- no_newline.txt = tiedosto, jonka viimeiseltä riviltä puuttuu rivinvaihto

Lisäksi ohjelman virhetilanteita testattiin erilaisilla virheellisillä syötteillä ja komennoilla. 

Testauksen perusteella ohjelma toimii odotetusti käsitellyissä testitapauksissa. 

Ohjelman lähdekoodi ja testauksessa käytetyt syötetiedostot löytyvät tästä repositoriosta. 
Tarkempi kuvaus toteutuksesta ja testauksen tuloksista esitetään erillisessä palautusdokumentissa.
