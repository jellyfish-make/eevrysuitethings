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

Attualmente sono disponibili cut e concat su YUV420p non compresso via CLI, con I/O a streaming e formato progetto YUVPROJ 1.

### Strumento 02 – Compositing (scheletro)

Riferimento principale: primi Nuke, per il compositing a nodi.

Stato: L2, caricamento primo frame YUV in un nodo con demo CLI.

## Passi completati

- scheletro C con Makefile e test automatici;
- cut/concat YUV in memoria e I/O streaming su file;
- modello di fedeltà e schede modulo;
- Strumento 01 Editing YUV con formato progetto YUVPROJ 1;
- Strumento 02 Compositing con grafo nodi, caricamento immagine YUV e demo CLI (L2);
- test manuali su Windows/MSYS2 e test automatico su file più grandi.

## Test manuale su Windows/MSYS2

- Build e test automatici: superati.
- `version` nel test manuale: `0.5.0-compositing-skeleton`.
- `comp-demo`: `CompGraph` con nodi `image` e `merge`.
- `concat`: `out.yuv` di 36 byte.
- `cut`: `cut.yuv` di 12 byte.
- `project-info`: `YUVPROJ 1`, width 4, height 2, clip `a.yuv` 0 2.
- File di test: `a.yuv` 24 byte, `b.yuv` 12 byte, `test.yuvproj` 46 byte.

## Obiettivi a breve termine

- confermare le scale di fedeltà per i predecessori;
- estendere Editing YUV con import e trim;
- estendere Compositing con effetti e keyframe;
- fare una revisione completa del codice dopo i prossimi aggiornamenti.

## Spirito e continuità

È un progetto personale e sperimental. Può essere interrotto o abbandonato; la documentazione serve a riprendere con chiarezza. Nessuna release, manutenzione o continuità è garantita. Dettagli in [Informazioni di progetto](docs/PROJECT.md).

## Documentazione

- [Informazioni di progetto](docs/PROJECT.md)
- [Modello di fedeltà](docs/FEDELTA.md)
- [Scheda tipo modulo](docs/MODULO_TEMPLATE.md)
- [Strumento 01 – Editing YUV](docs/moduli/01-editing-yuv.md)
- [Strumento 02 – Compositing](docs/moduli/02-compositing.md)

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
build/engine project-create OUTPUT WIDTH HEIGHT INPUT START COUNT
build/engine project-info PROJECT
build/engine comp-demo
build/engine comp-image-demo IMAGE WIDTH HEIGHT
build/engine version
```

I file di input devono contenere YUV420p non compresso con larghezza e altezza pari.

## Licenza

MIT.
