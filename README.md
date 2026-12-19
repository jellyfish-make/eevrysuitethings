# eevrysuitethings

Suite sperimentale open source per strumenti leggeri, veloci e professionali, ispirata ai programmi degli anni 2000.

## Obiettivo

- motore di calcolo CPU preciso e veloce;
- codice C modulare e sperimentale;
- CLI prima dell'interfaccia grafica;
- formati semplici e test automatici;
- documentazione di ogni modulo per riprendere dopo le pause.

## Stato

Prototipo YUV420p non compresso con cut e concat via CLI. L'I/O usa streaming a un frame alla volta; test unitari e benchmark sono inclusi.

## Documentazione

- [Modello di fedeltà](docs/FEDELTA.md)
- [Scheda tipo modulo](docs/MODULO_TEMPLATE.md)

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
