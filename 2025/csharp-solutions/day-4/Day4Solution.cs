public class Day4Solution
{
	string[] input = FileReader.GetFileContentsLines("day-4/input.txt");

	public string PartOneSolution()
	{
		return "Number of paper rolls accessible (part 1): " + SolvePass(input).Item1;
	}

	public string PartTwoSolution()
	{
		int sum = 0;
		int pass = 0;

		bool updated = true;

		while (updated)
		{
			pass++;
			Console.WriteLine("Pass nr. " + pass);

			int oldSum = sum;

			(int removed, string[] newlyMarked) = SolvePass(input);

			for (int i = 0; i < newlyMarked.Length; i++)
			{
				newlyMarked[i] = newlyMarked[i].Replace("x", ".");
			}

			input = newlyMarked;

			sum += removed;

			if (sum == oldSum) updated = false;
		}

		return "Number of paper rolls accessible (part 2): " + sum;
	}

	static (int, string[]) SolvePass(string[] input)
	{
		static int RollsInLine(string str)
		{
			int rolls = 0;

			foreach (char c in str)
			{
				if (c == '@') rolls++;
			}

			return rolls;
		}

		int sum = 0;

		string[] marked = new string[input.Length];

		for (int i = 0; i < input.Length; i++)
		{
			string line = input[i];

			for (int j = 0; j < line.Length; j++)
			{
				if (line[j] != '@') {marked[i] += "."; continue;}
				
				int adjacentRolls = 0;

				int offsetPrevious = j > 0 ? 1 : 0;
				int offsetNext = j < line.Length - 1 ? 1 : 0;

				if (i > 0)
				{
					string above = input[i - 1].Substring(j - offsetPrevious, 1 + offsetPrevious + offsetNext);

					adjacentRolls += RollsInLine(above);
				}

				string adjacentOnLine = offsetPrevious == 1 ? line[j - offsetPrevious].ToString() : "";
				adjacentOnLine += offsetNext == 1 ? line[j + offsetNext].ToString() : "";
				adjacentRolls += RollsInLine(adjacentOnLine);

				if (i < line.Length - 1)
				{
					string below = input[i + 1].Substring(j - offsetPrevious, 1 + offsetPrevious + offsetNext);

					adjacentRolls += RollsInLine(below);
				}

				if (adjacentRolls < 4) {sum++; marked[i] += "x";}
				else marked[i] += "@";
			}
		}

		Console.WriteLine(string.Join("\n", marked));

		return (sum, marked);
	}
}
