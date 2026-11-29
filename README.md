# Rezervimi i ulëseve në kinema

Projekt në C++ për rezervimin dhe anulimin e ulëseve në kinema — Grupi 4.

## Veçoritë

- Sallë me 5 rreshta (A–E) dhe 8 ulëse në secilin rresht.
- Hartë e sallës që tregon ulëset e lira (O) dhe të rezervuara (X).
- Rezervim dhe anulim sipas etiketës së ulëses (p.sh. B4).
- Kontroll i hyrjeve, parandalim i rezervimeve të dyfishta dhe njoftime të qarta.

## Ndërtimi dhe nisja

Me një përpilues C++17, p.sh. MinGW-w64: 

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o kinema
./kinema
```

Në Windows, nisni `kinema.exe` pas përpilimit. Programi përdor vetëm bibliotekën standarde të C++.
