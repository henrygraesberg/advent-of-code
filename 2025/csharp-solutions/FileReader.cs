using System.Text;

public class FileReader
{
	public static string GetFileContentStream(string filename)
	{
		string content;

		using (StreamReader streamReader = new(filename, Encoding.UTF8))
		{
			content = streamReader.ReadToEnd();
		}

		return content;
	}

	public static string[] GetFileContentsLines(string filename)
	{
		IEnumerable<string> contents = File.ReadLines(filename, Encoding.UTF8);

		return [..contents];
	}
}
