/*
9.- Implementar un optimizador de memoria slotmap genérico que tenga las funciones básicas de insert, erase, get, destroy, también implementar una función visualizador de memoria del slotmap, puede utilizar colores de ANSI.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define VERDE    "\033[1;32m"
#define ROJO     "\033[1;31m"
#define CIAN     "\033[1;36m"
#define AMARILLO "\033[1;33m"
#define RESET    "\033[0m"

typedef struct { uint32_t index; uint32_t generation; } SlotKey;
typedef struct { void* data; uint32_t generation; bool occupied; uint32_t next_free; } Slot;
typedef struct { Slot* slots; size_t capacity; size_t size; size_t elem_size; uint32_t free_head; } SlotMap;

SlotMap* slotmap_create(size_t capacity, size_t elem_size) {
    SlotMap* sm = malloc(sizeof(SlotMap));
    sm->slots = calloc(capacity, sizeof(Slot));
    sm->capacity = capacity; sm->size = 0; sm->elem_size = elem_size; sm->free_head = 0;
    for (size_t i = 0; i < capacity; i++) {
        sm->slots[i].generation = 1;
        sm->slots[i].occupied = false;
        sm->slots[i].next_free = (i + 1 < capacity) ? i + 1 : UINT32_MAX;
    }
    return sm;
}

SlotKey slotmap_insert(SlotMap* sm, const void* value) {
    SlotKey invalid = {UINT32_MAX, 0};
    if (sm->free_head == UINT32_MAX) return invalid;
    uint32_t idx = sm->free_head;
    Slot* s = &sm->slots[idx];
    sm->free_head = s->next_free;
    s->data = malloc(sm->elem_size);
    memcpy(s->data, value, sm->elem_size);
    s->occupied = true;
    sm->size++;
    return (SlotKey){idx, s->generation};
}

void* slotmap_get(SlotMap* sm, SlotKey key) {
    if (key.index >= sm->capacity) return NULL;
    Slot* s = &sm->slots[key.index];
    return (s->occupied && s->generation == key.generation) ? s->data : NULL;
}

bool slotmap_erase(SlotMap* sm, SlotKey key) {
    if (key.index >= sm->capacity) return false;
    Slot* s = &sm->slots[key.index];
    if (!s->occupied || s->generation != key.generation) return false;
    free(s->data); s->data = NULL; s->occupied = false;
    s->generation++; s->next_free = sm->free_head; sm->free_head = key.index; sm->size--;
    return true;
}

void slotmap_visualize(SlotMap* sm) {
    printf(CIAN "\n=== VISUALIZADOR DE MEMORIA SLOTMAP (Ocupados: %zu/%zu | FreeHead: %u) ===\n" RESET,
           sm->size, sm->capacity, sm->free_head);
    for (size_t i = 0; i < sm->capacity; i++) {
        Slot* s = &sm->slots[i];
        if (s->occupied)
            printf(VERDE "[Slot %zu | Gen:%u | OCUPADO | Dir:%p | Val:%d]\n" RESET, i, s->generation, s->data, *(int*)s->data);
        else
            printf(ROJO "[Slot %zu | Gen:%u | LIBRE   | NextFree:%u]\n" RESET, i, s->generation, s->next_free);
    }
}

void slotmap_destroy(SlotMap* sm) {
    for (size_t i = 0; i < sm->capacity; i++) if (sm->slots[i].occupied) free(sm->slots[i].data);
    free(sm->slots); free(sm);
    printf(AMARILLO "\nSlotMap destruido correctamente.\n" RESET);
}

int main() {
    SlotMap* sm = slotmap_create(5, sizeof(int));
    int a = 100, b = 200, c = 300, d = 400;
    SlotKey k1 = slotmap_insert(sm, &a);
    SlotKey k2 = slotmap_insert(sm, &b);
    SlotKey k3 = slotmap_insert(sm, &c);
    slotmap_visualize(sm);

    printf("\nEliminando Slot 1 (valor 200)...\n");
    slotmap_erase(sm, k2);
    slotmap_visualize(sm);

    printf("\nInsertando valor 400 (reutilizando hueco)...\n");
    SlotKey k4 = slotmap_insert(sm, &d);
    slotmap_visualize(sm);

    if (!slotmap_get(sm, k2)) printf("\nAcceso con clave antigua k2 bloqueado (Gen invalida).\n");
    slotmap_destroy(sm);
    return 0;
}
