# Architettura

## Principi

- elaborazione sulla CPU;
- buffer contigui e riutilizzabili;
- moduli separati e sperimenti isolati;
- comandi indipendenti dall'interfaccia;
- output deterministico;
- test e benchmark per ogni operazione importante.

## Prototipo YUV

- formato YUV420p non compresso;
- larghezza e altezza devono essere pari;
- cut copia un blocco contiguo di frame;
- concat unisce due sequenze con le stesse dimensioni;
- la destinazione deve essere zero-inizializzata e liberata con `yuv_sequence_free`;
- la CLI legge l'intero file in memoria; lo streaming sarà il passo successivo.
