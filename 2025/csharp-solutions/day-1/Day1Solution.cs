public class Day1Solution
{

	readonly string[] input = FileReader.GetFileContentsLines("day-1/input.txt");

	public string PartOneSolution()
	{
		int position = 50;
		int timesAtZero = 0;

		foreach (string line in input)
		{
			int increment = int.Parse(line.Remove(0, 1));

			switch (line[0])
			{
				case 'L':
					position -= increment;
					break;
				case 'R':
					position += increment;
					break;
				default:
					throw new Exception(line + " does not start with a an L or an R");
			}

			while (position < 0)  position = 100 + position;
			while (position > 99) position -= 100;
			if (position == 0) timesAtZero++;
		}

		return "Times at 0: " + timesAtZero;
	}

	public string PartTwoSolution()
	{
		int position = 50;
		int timesAtZero = 0;

		foreach (string line in input)
		{
			int increment = int.Parse(line.Remove(0, 1));

			switch (line[0])
			{
				case 'L':
					for (int i = 0; i < increment; i++)
					{
						position--;
						if (position < 0) position = 100 + position;
						if (position == 0) timesAtZero++;
					}
					break;
				case 'R':
					for (int i = 0; i < increment; i++)
					{
						position++;
						if (position > 99) position -= 100;
						if (position == 0) timesAtZero++;
					}
					break;
				default:
					throw new Exception(line + " does not start with a an L or an R");
			}
		}

		return "Times at 0: " + timesAtZero;
	}
}
