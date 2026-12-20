# Modulo: Compositing

## Riferimento

- Software e versione di riferimento: primi Nuke, come riferimento di compositing a nodi.
- Linea tracciata: nodi → immagini → effetti → keyframe → plugin.
- Scala di fedeltà proposta, da confermare:
  - L0: scheletro documentale.
  - L1: grafo di nodi in memoria con demo CLI.
  - L2: caricamento prima immagine YUV e nodi base.
  - L3: effetti e keyframe.
  - L4: plugin.

## Stato attuale

- Livello raggiunto: L2, scheletro preliminare; nessuna release pubblicata.
- Comportamenti implementati: grafo di nodi in memoria, aggiunta di nodi con input, caricamento del primo frame YUV in un nodo immagine e demo CLI `comp-demo` e `comp-image-demo`.
- Limiti: legge solo il primo frame; nessun rendering, formato progetto, effetto, keyframe o plugin.
- Prossimo passo: effetti e keyframe.

## Verifica

- Test: `make test`.
- Smoke test: `build/engine comp-demo` e `build/engine comp-image-demo IMAGE WIDTH HEIGHT`.
