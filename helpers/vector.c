#include "vector.h"
#include <string.h>

struct vector* vector_create(size_t esize)
{
    struct vector* vec = calloc(1, sizeof(struct vector));
    vec->esize = esize;
    vec->mindex = VECTOR_ELEMENT_INCREMENT;
    vec->data = calloc(vec->mindex, esize);
    vec->count = 0;
    vec->pindex = 0;
    vec->rindex = 0;
    vec->flags = 0;
    vec->saves = NULL;
    return vec;
}

void vector_free(struct vector* vector)
{
    if (vector->saves)
    {
        vector_free(vector->saves);
    }
    free(vector->data);
    free(vector);
}

static void vector_ensure_capacity(struct vector* vector, int needed_count)
{
    if (needed_count <= vector->mindex)
        return;

    int new_mindex = vector->mindex;
    while (new_mindex < needed_count)
        new_mindex += VECTOR_ELEMENT_INCREMENT;

    vector->data = realloc(vector->data, new_mindex * vector->esize);
    vector->mindex = new_mindex;
}

void* vector_at(struct vector* vector, int index)
{
    if (index < 0 || index >= vector->count)
        return NULL;
    return (char*)vector->data + (index * vector->esize);
}

void* vector_peek_ptr_at(struct vector* vector, int index)
{
    void* ptr_slot = vector_at(vector, index);
    if (!ptr_slot)
        return NULL;
    void* ptr;
    memcpy(&ptr, ptr_slot, sizeof(void*));
    return ptr;
}

void* vector_peek_no_increment(struct vector* vector)
{
    return vector_at(vector, vector->pindex);
}

void* vector_peek(struct vector* vector)
{
    void* val = vector_at(vector, vector->pindex);
    if (!val)
        return NULL;

    if (vector->flags & VECTOR_FLAG_PEEK_DECREMENT)
        vector->pindex--;
    else
        vector->pindex++;

    return val;
}

void* vector_peek_at(struct vector* vector, int index)
{
    vector->pindex = index;
    return vector_peek(vector);
}

void vector_set_flag(struct vector* vector, int flag)
{
    vector->flags |= flag;
}

void vector_unset_flag(struct vector* vector, int flag)
{
    vector->flags &= ~flag;
}

void vector_pop_last_peek(struct vector* vector)
{
    if (vector->flags & VECTOR_FLAG_PEEK_DECREMENT)
        vector->pindex++;
    else
        vector->pindex--;
}

void* vector_peek_ptr(struct vector* vector)
{
    void* ptr_slot = vector_peek(vector);
    if (!ptr_slot)
        return NULL;
    void* ptr;
    memcpy(&ptr, ptr_slot, sizeof(void*));
    return ptr;
}

void vector_set_peek_pointer(struct vector* vector, int index)
{
    vector->pindex = index;
}

void vector_set_peek_pointer_end(struct vector* vector)
{
    vector->pindex = vector->count - 1;
}

void vector_push(struct vector* vector, void* elem)
{
    vector_ensure_capacity(vector, vector->count + 1);
    void* dest = (char*)vector->data + (vector->count * vector->esize);
    memcpy(dest, elem, vector->esize);
    vector->count++;
}

void vector_push_at(struct vector* vector, int index, void* ptr)
{
    if (index < 0 || index > vector->count)
        return;

    vector_ensure_capacity(vector, vector->count + 1);

    char* base = (char*)vector->data;
    if (index < vector->count)
    {
        memmove(base + ((index + 1) * vector->esize),
                base + (index * vector->esize),
                (vector->count - index) * vector->esize);
    }

    memcpy(base + (index * vector->esize), ptr, vector->esize);
    vector->count++;
}

void vector_pop(struct vector* vector)
{
    if (vector->count == 0)
        return;
    vector->count--;
}

void vector_peek_pop(struct vector* vector)
{
    vector_peek(vector);
    vector_pop(vector);
}

void* vector_back(struct vector* vector)
{
    return vector_at(vector, vector->count - 1);
}

void* vector_back_or_null(struct vector* vector)
{
    if (vector->count == 0)
        return NULL;
    return vector_back(vector);
}

void* vector_back_ptr(struct vector* vector)
{
    void* ptr_slot = vector_back(vector);
    void* ptr;
    memcpy(&ptr, ptr_slot, sizeof(void*));
    return ptr;
}

void* vector_back_ptr_or_null(struct vector* vector)
{
    if (vector->count == 0)
        return NULL;
    return vector_back_ptr(vector);
}

const char* vector_string(struct vector* vec)
{
    return (const char*)vec->data;
}

bool vector_empty(struct vector* vector)
{
    return vector->count == 0;
}

void vector_clear(struct vector* vector)
{
    vector->count = 0;
    vector->pindex = 0;
    vector->rindex = 0;
}

int vector_count(struct vector* vector)
{
    return vector->count;
}

int vector_fread(struct vector* vector, int amount, FILE* fp)
{
    vector_ensure_capacity(vector, vector->count + amount);
    void* dest = (char*)vector->data + (vector->count * vector->esize);
    int actually_read = fread(dest, vector->esize, amount, fp);
    vector->count += actually_read;
    return actually_read;
}

void* vector_data_ptr(struct vector* vector)
{
    return vector->data;
}

int vector_insert(struct vector* vector_dst, struct vector* vector_src, int dst_index)
{
    if (dst_index < 0 || dst_index > vector_dst->count)
        return -1;

    int src_count = vector_src->count;
    vector_ensure_capacity(vector_dst, vector_dst->count + src_count);

    char* dst_base = (char*)vector_dst->data;
    if (dst_index < vector_dst->count)
    {
        memmove(dst_base + ((dst_index + src_count) * vector_dst->esize),
                dst_base + (dst_index * vector_dst->esize),
                (vector_dst->count - dst_index) * vector_dst->esize);
    }

    memcpy(dst_base + (dst_index * vector_dst->esize), vector_src->data,
           src_count * vector_dst->esize);

    vector_dst->count += src_count;
    return 0;
}

int vector_pop_at_data_address(struct vector* vector, void* address)
{
    char* base = (char*)vector->data;
    int index = ((char*)address - base) / vector->esize;
    vector_pop_at(vector, index);
    return index;
}

int vector_pop_value(struct vector* vector, void* val)
{
    for (int i = 0; i < vector->count; i++)
    {
        void* elem = vector_at(vector, i);
        if (memcmp(elem, val, vector->esize) == 0)
        {
            vector_pop_at(vector, i);
            return i;
        }
    }
    return -1;
}

void vector_pop_at(struct vector* vector, int index)
{
    if (index < 0 || index >= vector->count)
        return;

    char* base = (char*)vector->data;
    if (index < vector->count - 1)
    {
        memmove(base + (index * vector->esize),
                base + ((index + 1) * vector->esize),
                (vector->count - index - 1) * vector->esize);
    }
    vector->count--;
}

void vector_peek_back(struct vector* vector)
{
    if (vector->flags & VECTOR_FLAG_PEEK_DECREMENT)
        vector->pindex++;
    else
        vector->pindex--;
}

int vector_current_index(struct vector* vector)
{
    return vector->count;
}

void vector_save(struct vector* vector)
{
    if (!vector->saves)
        vector->saves = vector_create(sizeof(struct vector));

    struct vector state_copy = *vector;
    state_copy.saves = NULL;
    vector_push(vector->saves, &state_copy);
}

void vector_restore(struct vector* vector)
{
    if (!vector->saves || vector->saves->count == 0)
        return;

    struct vector* last = vector_back(vector->saves);
    vector->pindex = last->pindex;
    vector->rindex = last->rindex;
    vector->mindex = last->mindex;
    vector->count = last->count;
    vector->flags = last->flags;
    vector_pop(vector->saves);
}

void vector_save_purge(struct vector* vector)
{
    if (!vector->saves || vector->saves->count == 0)
        return;
    vector_pop(vector->saves);
}

size_t vector_element_size(struct vector* vector)
{
    return vector->esize;
}

struct vector* vector_clone(struct vector* vector)
{
    struct vector* clone = vector_create(vector->esize);
    vector_ensure_capacity(clone, vector->count);
    memcpy(clone->data, vector->data, vector->count * vector->esize);
    clone->count = vector->count;
    clone->pindex = vector->pindex;
    clone->rindex = vector->rindex;
    clone->flags = vector->flags;
    return clone;
}
