// The mesh and the texture of each object. Defined in obj_mstx.cpp; the names are ours.
#ifndef OBJ_MSTX_H
#define OBJ_MSTX_H

int LoadTextureOnce(const char* name, int hasOwnTexture, int isOnDevice);
int GetAnim(const char* name, char* path, int* mesh, int* texture, int hasOwnTexture, int isOnDevice);

#endif
