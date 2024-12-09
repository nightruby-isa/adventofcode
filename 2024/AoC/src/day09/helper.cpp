#include "helper.hpp"

#include "helper/map.hpp"
#include "helper/vector.hpp"

nightruby::aoc::day09::State nightruby::aoc::day09::convertLine(const std::string& line, const State& state) {
    std::vector<int32_t> diskMap(line.length());

    for (int i = 0; i < line.length(); ++i) {
        //chars are ints so 9-0 represents ascii code 9 - ascii code 0 and results in the offset from 0 => 9
        diskMap[i] = line[i] - '0';
    }
    
    return {.diskMap = diskMap};
}

std::vector<std::vector<int32_t>> nightruby::aoc::day09::cleanupFreeSpace(std::vector<int32_t> diskMap) {
    std::vector<std::vector<int32_t>> blockMap;
    
    int32_t fillCount = 0;

    int32_t diskIdx = 0;
    int32_t diskFillIdx = diskMap.size() - 1;

    // if uneven diskMap last entry is free space
    if (diskFillIdx%2 == 1) {
        diskFillIdx--;
    }
    
    while (diskFillIdx > diskIdx) {
        if (diskIdx%2 == 1) {
            int32_t blockCount = diskMap[diskFillIdx];

            for (int i = 0; i < diskMap[diskIdx]; ++i) {
                blockMap.insert(blockMap.end(), { diskFillIdx/2, blockCount });
                fillCount++;

                if (fillCount == blockCount) {
                    // skip free idx;
                    diskFillIdx -= 2;
                    fillCount = 0;
                    blockCount = diskMap[diskFillIdx];

                    if (diskFillIdx < diskIdx) {
                        break;
                    }
                }
            }

            diskIdx++;
        } else {
            for (int i = 0; i < diskMap[diskIdx]; ++i) {
                blockMap.insert(blockMap.end(), { diskIdx / 2, diskMap[diskIdx] });
            }

            diskIdx++;
        }
    }

    if (fillCount != 0) {
        int32_t blockCount = diskMap[diskFillIdx];
        for (int i = fillCount; i < blockCount; ++i) {
            blockMap.insert(blockMap.end(), { diskFillIdx/2, blockCount });
        }
    }

    return blockMap;
}

std::vector<std::vector<int32_t>> nightruby::aoc::day09::basicDefrag(std::vector<int32_t> diskMap) {
    const int32_t diskSize = sum(diskMap);
    std::vector<std::vector<int32_t>> blockMap = std::vector<std::vector<int32_t>>(diskSize);
    std::unordered_map<int32_t, int32_t> fileIndex;
    int32_t lastFileIdx = 0;

    int32_t blockIdx = 0;

    for (int diskIdx = 0; diskIdx < diskMap.size(); ++diskIdx) {
        int32_t idx = -1;

        if (diskIdx%2 == 0) {
            idx = diskIdx/2;
            fileIndex.insert_or_assign(idx, blockIdx);
            lastFileIdx = idx;
        }
        
        auto size = diskMap[diskIdx];

        const int32_t endBlock = blockIdx + diskMap[diskIdx];
        for (; blockIdx < endBlock; ++blockIdx) {
            blockMap[blockIdx] = { idx, size };
        }
    }

    for (; lastFileIdx > 0; --lastFileIdx) {
        const int32_t currentMoveIdx = findOrThrow(fileIndex, lastFileIdx);
        int32_t insertIdx = 0;
        const int32_t fileSize = blockMap[currentMoveIdx][1];
        while (insertIdx < currentMoveIdx) {
            const int32_t currentSize = blockMap[insertIdx][1];
            if (blockMap[insertIdx][0] == -1
                && fileSize <= currentSize) {
                break;
            }
            insertIdx += currentSize;
        }

        if (insertIdx == currentMoveIdx) {
            continue;
        }

        fileIndex.insert_or_assign(lastFileIdx, insertIdx);

        const int32_t emptySize = blockMap[insertIdx][1];
        for (int i = insertIdx; i < insertIdx + fileSize; ++i) {
            blockMap[i] = { lastFileIdx, fileSize };
        }
        for (int i = insertIdx + fileSize; i < insertIdx + emptySize; ++i) {
            blockMap[i] = { -1, emptySize - fileSize };
        }

        int32_t updateEmptySpaceStartIdx = currentMoveIdx;
        if (updateEmptySpaceStartIdx > 0 && blockMap[updateEmptySpaceStartIdx-1][0] == -1) {
            updateEmptySpaceStartIdx -= blockMap[updateEmptySpaceStartIdx-1][1];
        }

        int32_t updateEmptySpaceEndIdx = currentMoveIdx + fileSize;
        if (updateEmptySpaceEndIdx < blockMap.size() && blockMap[updateEmptySpaceEndIdx][0] == -1) {
            updateEmptySpaceEndIdx += blockMap[updateEmptySpaceEndIdx][1];
        }

        int32_t newSpaceSize = updateEmptySpaceEndIdx - updateEmptySpaceStartIdx;
        for (int i = updateEmptySpaceStartIdx; i < updateEmptySpaceEndIdx; ++i) {
            blockMap[i] = { -1, newSpaceSize };
        }
    }

    return blockMap;
}

int64_t nightruby::aoc::day09::calcChecksum(std::vector<std::vector<int32_t>> blockMap) {
    int64_t checksum = 0;

    for (int i = 0; i < blockMap.size(); ++i) {
        if (blockMap[i][0] != -1)
        checksum += (blockMap[i][0] * i);
    }
    
    return checksum;
}
