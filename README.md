# eevrysuitethings

Suite sperimentale open source per strumenti leggeri, veloci e professionali, ispirata ai programmi degli anni 2000.

## Obiettivo

- motore di calcolo CPU preciso e veloce;
- codice C modulare e sperimentale;
- CLI prima dell'interfaccia grafica;
- formati semplici e test automatici;
- documentazione di ogni modulo per riprendere dopo le pause.

## Stato

Prototipo preliminare, nessuna release pubblicata.

### Strumento 01 – Editing YUV

Riferimenti principali: workflow di editing lineare di Sony Vegas/Sonic Foundry Vegas e prime versioni di Adobe Premiere. Il codice è originale in C.

Attualmente sono disponibili cut e concat su YUV420p non compresso via CLI, con I/O a streaming.

Obiettivi a breve termine:

- definire la scala di fedeltà per l'editing;
- aggiungere un formato progetto semplice e versionato;
- estendere le operazioni con import e trim;
- verificare il comportamento su file più grandi.

## Documentazione

- [Modello di fedeltà](docs/FEDELTA.md)
- [Scheda tipo modulo](docs/MODULO_TEMPLATE.md)
- [Strumento 01 – Editing YUV](docs/moduli/01-editing-yuv.md)

## Build

```sh
make
make test
make benchmark
```

## Uso

```sh
build/engine cut INPUT OUTPUT WIDTH HEIGHT START COUNT
build/engine concat INPUT_A INPUT_B OUTPUT WIDTH HEIGHT
build/engine version
```

I file di input devono contenere YUV420p non compresso con larghezza e altezza pari.

## Licenza

MIT.
