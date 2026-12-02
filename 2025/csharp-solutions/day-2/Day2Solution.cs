public class Day2Solution
{
	static string[] GetFileContents(string filename)
	{
		return FileReader.GetFileContentStream(filename).Split(",");
	}

	readonly string[] input = GetFileContents("day-2/input.txt");

	public string PartOneSolution()
	{
		Int64 invalidIdsSum = 0;

		foreach (string range in input)
		{
			string[] rangeSplit = range.Split("-");
			Int64 start = Int64.Parse(rangeSplit[0]);
			Int64 end = Int64.Parse(rangeSplit[1]);

			for (Int64 i = start; i <= end; i++)
			{
				// Split number down the middle and compare the two sides
				// If they are equal, they are invalid
				string iString = i.ToString();

				// If the length of the number is not an even number, it cannot be an invalid ID
				// Since the indvalid IDs sequence is always repeated twice
				if (iString.Length % 2 != 0) continue;

				string iFirstPart = iString[..(iString.Length / 2)];
				string iSecondPart = iString[(iString.Length / 2)..];

				if (iFirstPart == iSecondPart) invalidIdsSum += i;
			}
		}

		return "Sum of invalid IDs for part 1 is: " + invalidIdsSum.ToString();
	}

	public string PartTwoSolution()
	{
		Int64 invalidIdsSum = 0;

		foreach (string range in input)
		{
			string[] rangeSplit = range.Split("-");
			Int64 start = Int64.Parse(rangeSplit[0]);
			Int64 end = Int64.Parse(rangeSplit[1]);

			for (Int64 i = start; i <= end; i++)
			{
				// Walk through each char of the number
				// and identify repeated sequences
				string iString = i.ToString();

				for (int j = 1; j < iString.Length; j++)
				{
					// Split string into equal chunks
					// If the string cannot be split into the desired size of chunk, continue
					if (iString.Length % j != 0) continue;

					string[] chunks = [..Enumerable.Range(0, iString.Length / j).Select(k => iString.Substring(k * j, j))];
					bool valid = false;

					for (int k = 1; k < chunks.Length; k++)
					{
						if (chunks[k] != chunks[k - 1])
						{
							valid = true;
							break;
						}
					}

					if (!valid)
					{
						invalidIdsSum += i;
						break;
					}
				}
			}
		}

		return "Sum of invalid IDs for part 2 is: " + invalidIdsSum.ToString();
	}
}
