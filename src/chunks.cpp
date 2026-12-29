#include "chunks.h"

namespace Engine {

Chunks::Chunks()
{
    noise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    noise.SetSeed(mt());
    noise.SetFrequency(0.02f);
    noise.SetFractalOctaves(4);
    spdlog::info("Chunks System initialized successfully");
}

Chunks::~Chunks()
{
    chunkCubes.clear();
    chunkMap.clear();
    spdlog::info("Chunks System destroyed successfully");
}

void Chunks::GenChunks(Shader shader)
{
    playerPos = Camera::getCameraPos();
    if (glm::distance(playerPos.x, lastPlayerPos.x) >= 16.0f) needToUpdate = true;
    if (glm::distance(playerPos.z, lastPlayerPos.z) >= 16.0f) needToUpdate = true;

    if (needToUpdate) {
        playerChunkX = std::floor(playerPos.x / chunkSize);
        playerChunkZ = std::floor(playerPos.z / chunkSize);
        chunkCubes.clear();

        for (int xt = playerChunkX - renderDistance; xt <= playerChunkX + renderDistance; xt++) {
            for (int zt = playerChunkZ - renderDistance; zt <= playerChunkZ + renderDistance; zt++) {
                uint64_t keyX = static_cast<uint32_t>(xt);
                uint64_t keyZ = static_cast<uint32_t>(zt);
                chunkId = (keyX << 32) | keyZ;

                if (chunkMap.find(chunkId) == chunkMap.end()) {
                    chunkCubes.clear();
                    std::thread worker(&Chunks::createChunk, this, xt, zt);
                    worker.join();
                    chunkMap.emplace(chunkId, ChunkData{
                        std::make_unique<VertexBuffer>(chunkCubes.data(), chunkCubes.size() * sizeof(glm::vec3)),
                        static_cast<int>(chunkCubes.size())
                    });
                }
            }
        }

        spdlog::info("Chunk update: playerPos=({:.2f}, {:.2f}, {:.2f}), playerChunk=({}, {}), needToUpdate={}, totalChunks={}",
            playerPos.x, playerPos.y, playerPos.z,
            playerChunkX, playerChunkZ, needToUpdate, chunkMap.size());
        lastPlayerPos = playerPos;
    }

    needToUpdate = false;
    shader.UseShaders();

    for (auto& [id, chunk] : chunkMap) {
        uint64_t xt = static_cast<uint64_t>(id >> 32);
        uint64_t zt = static_cast<uint64_t>(id & 0xFFFFFFFF);
        if (std::abs(static_cast<int>(xt) - playerChunkX) > renderDistance ||
            std::abs(static_cast<int>(zt) - playerChunkZ) > renderDistance) continue;

        chunk.vertexBuffer->Bind();
        instanceArray.LinkAttrib(3, 3 * sizeof(float), 0);
        glVertexAttribDivisor(3, 1);
        glDrawElementsInstanced(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0, chunk.cubeCount);
    }
}

void Chunks::createChunk(int xt, int zt)
{
    for (int y = minTerrainY; y < maxTerrainY; y++) {
        for (int z = zt * chunkSize; z < (zt + 1) * chunkSize; z++) {
            for (int x = xt * chunkSize; x < (xt + 1) * chunkSize; x++) {
                if (getBlock(x, y, z) != BlockState::AIR && isAirNextToBlock(x, y, z))
                    chunkCubes.emplace_back((float)x * offset, (float)y * offset, (float)z * offset);
            }
        }
    }
}

int Chunks::getTerrainHeight(int x, int z)
{
    constexpr float baseHeight = 4.0f;
    constexpr float hillAmplitude = 8.0f;
    return static_cast<int>(std::floor(baseHeight + noise.GetNoise(static_cast<float>(x), static_cast<float>(z)) * hillAmplitude));
}

Chunks::BlockState Chunks::getBlock(int x, int y, int z)
{
    if (y < minTerrainY) return BlockState::STONE;
    if (y >= maxTerrainY) return BlockState::AIR;
    if (y <= getTerrainHeight(x, z)) return BlockState::STONE;
    return BlockState::AIR;
}

bool Chunks::isAirNextToBlock(int x, int y, int z)
{
    if (getBlock(x + 1, y, z) == BlockState::AIR) return true;
    if (getBlock(x - 1, y, z) == BlockState::AIR) return true;
    if (getBlock(x, y + 1, z) == BlockState::AIR) return true;
    if (getBlock(x, y - 1, z) == BlockState::AIR) return true;
    if (getBlock(x, y, z + 1) == BlockState::AIR) return true;
    if (getBlock(x, y, z - 1) == BlockState::AIR) return true;
    return false;
}

}
