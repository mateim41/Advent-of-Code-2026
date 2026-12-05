using System;
using System.Collections.Generic;
using System.Linq;

namespace Day3; // ProjectName.CheckForSquares

internal class Program
{
    static void Main(string[] args)
    {
        List<string> grid = [.. from row in File.ReadAllLines("./inputs/input.txt") select row];
        File.WriteAllText("output.txt", string.Join('\n', grid));
        int numberOfSquares = 0;

        for (int i = 0; i < grid.Count; i++)
        {
            string temp = grid[i];
            for (int j = 0; j < temp.Length; j++)
            {
                if (temp[j] == '#') // I need to remain on the first one and check all possibilities before moving on
                    numberOfSquares += CheckForSquaresWithRotation(grid, i, j);
            }
        }
        System.Console.WriteLine(numberOfSquares);
    }

    static int CheckForSquares(List<string> grid, int startRow, int startIndex)
    {
        // trebuie sa caut toate patratele incepand de la startingIndex, facand toate posibilitatile
        // cu startingIndex inainte de a merge mai departe
        /*
            #.###
            .##.#
            ##.##
            .#.#.
            .##.#
        */
        string row1 = grid[startRow];
        char corner1 = row1[startIndex];
        int numberOfSquares = 0;
        // pot avea patrat doar daca primele 2 colturi sunt pe aceeasi linie
        for (int j = startIndex + 1; j < row1.Length; j++)
        {
            if (row1[j] == '#')
            {
                char corner2 = row1[j];
                int distance = j - startIndex - 1;
                int nextRow = startRow + distance + 1;
                if (nextRow > grid.Count - 1)
                    break; // inseamna ca depases bounds-urile gridului si nu am patrat pt respectivul copac
                if (grid[nextRow][startIndex] == '#' && grid[nextRow][j] == '#')
                    numberOfSquares++;
            }
        }

        return numberOfSquares;
    }

    static int CheckForSquaresWithRotation(List<string> grid, int startRow, int startIndex)
    {
        int numberOfRotatedSquares = 0;
        string row = grid[startRow];
        int distance = 0;
        int nextRow = 0;
        // char corner1 = row[startIndex];
        for (int j = startIndex + 1; j < row.Length; j++)
        {
            distance = j - startIndex - 1;
            if (row[j] == '#')
            {
                // char corner2 = row[j];
                nextRow = startRow + distance + 1;
                if (nextRow > grid.Count - 1)
                    break;
                if (grid[nextRow][startIndex] == '#' && grid[nextRow][j] == '#')
                    numberOfRotatedSquares++;
            }
            // vreau sa verific oricum daca exista vreun patrat rotit
            int temp = startRow;
            while (temp < grid.Count)
            {
                int currentRow = temp + 1; bool found = false;
                while (!found)
                {
                    if (currentRow == grid.Count)
                        break;
                    if (grid[currentRow][j] == '#')
                        found = true;
                    else
                        currentRow++;
                }
                int rotatedDistance = currentRow - startRow;
                temp = currentRow;
                
                if (currentRow == grid.Count ||
                    currentRow + distance + 1 >= grid.Count ||
                    currentRow - rotatedDistance < 0 ||
                    currentRow + distance + 1 - rotatedDistance < 0 ||
                    startIndex - rotatedDistance < 0)
                    continue;

                char corner2 = grid[currentRow][j];
                char corner3 = grid[currentRow + distance + 1][j - rotatedDistance];
                char corner4 = grid[currentRow + distance + 1 - rotatedDistance][startIndex - rotatedDistance];
                if (corner2 == '#' && corner3 == '#' && corner4 == '#')
                    numberOfRotatedSquares++;
                
            }
        }

        return numberOfRotatedSquares;
    }

}