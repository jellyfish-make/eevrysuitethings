# Modulo: Compositing

## Riferimento

- Software e versione di riferimento: primi Nuke, come riferimento di compositing a nodi.
- Linea tracciata: nodi → immagini → effetti → keyframe → plugin.
- Scala di fedeltà proposta, da confermare:
  - L0: scheletro documentale.
  - L1: grafo di nodi in memoria con demo CLI.
  - L2: caricamento immagini YUV e nodi base.
  - L3: effetti e keyframe.
  - L4: plugin.

## Stato attuale

- Livello raggiunto: L1, scheletro preliminare; nessuna release pubblicata.
- Comportamenti implementati: grafo di nodi in memoria, aggiunta di nodi con input e demo CLI `comp-demo`.
- Limiti: nessun rendering, formato progetto, effetto, keyframe o plugin.
- Prossimo passo: caricamento immagini YUV e nodi base.

## Verifica

- Test: `make test`.
- Smoke test: `build/engine comp-demo`.
