# Modulo: Editing YUV

## Riferimento

- Software e versione di riferimento: Sony Vegas/Sonic Foundry Vegas e prime versioni di Adobe Premiere, come riferimento di workflow di editing lineare.
- Linea tracciata: clip → timeline → cut/concat → file progetto → codec → workflow professionali.
- Scala di fedeltà proposta, da confermare durante lo studio:
  - L0: scheletro CLI e build.
  - L1: cut/concat su YUV420p grezzo con streaming.
  - L2: file progetto semplice e versionato.
  - L3: timeline con import e trim.
  - L4: codec base e workflow editing più completi.

## Stato attuale

- Livello raggiunto: L2, prototipo preliminare; nessuna release pubblicata.
- Comportamenti implementati: cut e concat YUV420p via CLI, I/O a streaming, formato progetto YUVPROJ 1 con project-create e project-info.
- Limiti: solo YUV420p non compresso, dimensioni pari, percorsi dei clip senza spazi, nessun audio, codec o GUI.
- Prossimo passo: timeline con import e trim.

## Verifica

- Test automatici: `make test`.
- Benchmark: `make benchmark`.
- Smoke test CLI di cut, concat, project-create e project-info.
- Test manuale su Windows/MSYS2: build e test superati; `concat` produce `out.yuv` di 36 byte, `cut` produce `cut.yuv` di 12 byte; `project-info` mostra `YUVPROJ 1`, width 4, height 2, clip `a.yuv` 0 2.
- Test automatico su file più grandi: 320×240, 30 frame per file, concat e cut verificati.
