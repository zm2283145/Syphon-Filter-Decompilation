#include "sf/recovered.h"

int32_t EGSFileGetFileSize(const SfFile *file, uint32_t *size)
{
    if (file == NULL || size == NULL)
        return 1;
    *size = file->size;
    return 0;
}

int32_t EGSFileGetBufferSize(const SfFile *file, uint32_t *size)
{
    if (file == NULL || size == NULL)
        return 1;
    if (file->storage_08 < 0)
        *size = file->size;
    else
        *size = ((file->size + 0x7ffu) >> 11) << 11;
    return 0;
}

uint32_t EGSHogGetBlockCount(const SfHog *hog)
{
    const SfHogHeader *header;
    if (hog == NULL)
        return 1;
    header = (const SfHogHeader *)(uintptr_t)hog->header;
    if (header == NULL)
        return 1;
    return header->block_count;
}
