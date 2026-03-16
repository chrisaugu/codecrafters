#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>
#include <ostream>

// #include "zlib/zlib.h"

// using namespace std

struct Blob
{
    int pos;
};

struct File 
{
    Blob data[100];
};

int total_size;
int blob_check(int[50][50], int, int);
int read_blob(std::string fileName);

int main(int argc, char *argv[])
{
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    if (argc < 2) {
        std::cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }
    
    std::string command = argv[1];
    std::string option = argv[2];
    std::string filename = argv[3];

    // int i = 0;
    // while (i < argc)
    // {
    //     std::cout << "program " << argv[i] << std::endl;
    //     i++;
    // }
    
    if (command == "init") {
        std::cout << "he;;" << std::endl;
        try {
            std::filesystem::create_directory(".git");
            std::filesystem::create_directory(".git/objects");
            std::filesystem::create_directory(".git/refs");
    
            std::ofstream headFile(".git/HEAD");
            if (headFile.is_open()) {
                headFile << "ref: refs/heads/main\n";
                headFile.close();
            } else {
                std::cerr << "Failed to create .git/HEAD file.\n";
                return EXIT_FAILURE;
            }
    
            std::cout << "Initialized git directory\n";
        } catch (const std::filesystem::filesystem_error& e) {
            std::cerr << e.what() << '\n';
            return EXIT_FAILURE;
        }
    }
    else if (command == "cat-file") {
        // read blob file
        std::cerr << "Reading blob from " << command << '\n';

        std::string filepath = ".git/objects";
        filepath += "/";
        filepath += filename[0];
        filepath += filename[1];
        filepath += "/";
        filepath += filename.substr(2);

        read_blob(filepath);

        return EXIT_FAILURE;
    } else {
        std::cerr << "Unknown command " << command << '\n';
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}


int read_blob(std::string fileName) 
{
    std::ifstream inputFile;
    int grid[50][50],
        x_count,
        y_count,
        blob_size;
    std::string line;
    char num;
    int a = 0;

    inputFile.open(fileName);

    if (inputFile) {
        while (getline(inputFile, line))
        {
            if (line.begin() != line.end()) 
            {
                char dash;

                std::stringstream iss(line);

                iss >> num;

                if (a <= 15)
				{
					std::cout << line;
					std::cout << std::endl;
					a++;
				}
            }
        }
    }
    else 
    {
		std::cout << "The file could not be opened." << std::endl;
	}

    // blob_size = blob_check(grid, 0, 1);

    // std::cin.ignore();
    // std::cin.get();

    return 0;
}

void write_blob() {
}

void output_blob() 
{
    
}

int blob_check(int pic_grid[50][50], int x, int y) 
{
    if (pic_grid[x][y] == 0 || (x < 0 || x > 4) || (y < 0 || y > 4)) 
    {
        total_size = 0;
    }
    else 
    {
		pic_grid[x][y] = 0;
		total_size = 1 + blob_check(pic_grid, x, y) + blob_check(pic_grid, x + 1, y + 1) + blob_check(pic_grid, x - 1, y - 1) +
			blob_check(pic_grid, x + 1, y) + blob_check(pic_grid, x - 1, y) + blob_check(pic_grid, x, y + 1) + blob_check(pic_grid, x, y - 1) +
			blob_check(pic_grid, x + 1, y - 1) + blob_check(pic_grid, x - 1, y + 1);
	}

	return total_size;
}

std::string hash_object() 
{
    std::string hash;

    return hash;
}

void decompress_file() 
{

}

void compress_file() 
{
	// const unsigned char pData[] = {  };
	// unsigned long nDataSize = 100;

	// printf("Initial size: %d\n", nDataSize);

	// unsigned long nCompressedDataSize = nDataSize;
	// unsigned char * pCompressedData = new unsigned char[nCompressedDataSize];
	
	// int nResult = compress2(pCompressedData, &nCompressedDataSize, pData, nDataSize, 9);

	// if (nResult == Z_OK)
	// {
	// 	printf("Compressed size: %d\n", nCompressedDataSize);

	// 	unsigned char * pUncompressedData = new unsigned char[nDataSize];
	// 	nResult = uncompress(pUncompressedData, &nDataSize, pCompressedData, nCompressedDataSize);
	// 	if (nResult == Z_OK)
	// 	{
	// 		printf("Uncompressed size: %d\n", nDataSize);
	// 		if (memcmp(pUncompressedData, pData, nDataSize) == 0)
	// 			printf("Great Success\n");
	// 	}
	// 	delete [] pUncompressedData;
	// }

	// delete [] pCompressedData;

	// return 0;
}