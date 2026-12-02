public class Day5Solution
{
	readonly string[] input = FileReader.GetFileContentsLines("day-5/input.txt");

	private static (string[], string[]) SplitArray(string[] arr)
	{
		int indexOfEmptyString = Array.FindIndex(arr, str => str == "");
		string[] partOne = [..arr.Take(indexOfEmptyString)];
		string[] partTwo = [..arr.Skip(1 + indexOfEmptyString)];

		return (partOne, partTwo);
	}

	public string PartOneSolution()
	{
		int freshIngredients = 0;

		(string[] rangesStrings, string[] ids) = SplitArray(input);

		(long, long)[] ranges = new (long, long)[rangesStrings.Length];

		for (int i = 0; i < ranges.Length; i++)
		{
			string[] startAndEnd = rangesStrings[i].Split("-");
			long start = long.Parse(startAndEnd[0]);
			long end = long.Parse(startAndEnd[1]);

			ranges[i] = (start, end);
		}

		foreach (string id in ids)
		{
			foreach (var range in ranges)
			{
				long idLong = long.Parse(id);

				if (range.Item1 <= idLong && idLong <= range.Item2)
				{
					freshIngredients++;
					break;
				}
			}
		}

		return "Amount of fresh ingredients (part 1): " + freshIngredients;
	}
}
