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

- Livello raggiunto: L1, prototipo preliminare; nessuna release pubblicata.
- Comportamenti implementati: cut e concat YUV420p via CLI, I/O a streaming.
- Limiti: solo YUV420p non compresso, dimensioni pari, nessun audio, codec o GUI.
- Prossimo passo: definire la scala definitiva e aggiungere un formato progetto semplice e versionato.

## Verifica

- Test: `make test`.
- Benchmark: `make benchmark`.
- Smoke test CLI di cut e concat.
