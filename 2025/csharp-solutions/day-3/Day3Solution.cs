public class Day3Solution
{
	readonly string[] input = FileReader.GetFileContentsLines("day-3/input.txt");

	public string PartOneSolution()
	{
		int sum = 0;

		foreach (string line in input)
		{
			char tensPlace = '0';
			char onesPlace = '0';

			for (int i = 0; i < line.Length - 1; i++)
			{
				if (line[i] <= tensPlace) continue;

				tensPlace = line[i];
				onesPlace = line[i + 1];

				for (int j = i + 1; j < line.Length; j++)
				{
					if (line[j] <= onesPlace) continue;

					onesPlace = line[j];
				}
			}

			sum += int.Parse(string.Join("", tensPlace, onesPlace));
		}

		return "Sum of maximum joltage for part 1 is: " + sum;
	}
}
