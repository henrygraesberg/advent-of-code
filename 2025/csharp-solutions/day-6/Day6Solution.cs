public class Day6Solution
{
	readonly string[] input = FileReader.GetFileContentsLines("day-6/input.txt");
	private string[][] ProcessFileContents()
	{
		string[][] lines = new string[input.Length][];

		foreach (var line in input.Index())
		{
			List<string> lineParsed = [..line.Item.Split(" ")];
			lineParsed.RemoveAll(el => el == "");
			lines[line.Index] = [..lineParsed];
		}

		return lines;
	}

		private static long SolveProblems(int[] input, string mathOperator)
	{
		long sum = 0;

		switch (mathOperator)
			{
				case "+":
					sum = input.Sum();
					break;
				case "*":
					sum += input[0];

					for (int j = 1; j < input.Length; j++)
					{

						sum *= input[j];
					}

					break;
				default:
					break;
			}

			Console.WriteLine(string.Join(",", input));
			Console.WriteLine(sum);

			return sum;
	}

	public string PartOneSolution()
	{
		long sum = 0;

		string[][] contents = ProcessFileContents();

		for (int i = 0; i < contents[0].Length; i++)
		{
			string mathematicalOperator = contents[^1][i]; // Means last element I guess

			List<int> numbers = [];

			for (int j = 0; j < contents.Length - 1; j++)
			{
				numbers.Add(int.Parse(contents[j][i]));
			}

			sum += SolveProblems(numbers.ToArray(), mathematicalOperator);
		}

		return "Sum of all questions (part 1): " + sum;
	}
}
