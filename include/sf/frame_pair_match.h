/* Included as the complete body of each frame-pair entry so they can be compiled independently. */
SfMatrix32 matrix;
SfVector3 *origin = (SfVector3 *)output;
int32_t status = EGSFrameGetMatrix(frame, relative, (uint32_t *)&matrix);
ApplyMatrixLV(&matrix, (const SfVector3 *)input, origin);
origin->word[0] += matrix.translation[0];
origin->word[1] += matrix.translation[1];
origin->word[2] += matrix.translation[2];
ApplyMatrixLV(&matrix, (const SfVector3 *)(input + 16), (SfVector3 *)(output + 16));
return status;
