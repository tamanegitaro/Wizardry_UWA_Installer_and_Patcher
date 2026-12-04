// Wizardry DOSBox-X Launcher 2.2 - part of UWA Tools (UWA Installer)
// Copyright (C) 2026 tamanegi_taro
//
// This program is free software; you can redistribute it and/or modify it under the terms of the
// GNU General Public License as published by the Free Software Foundation; either version 2 of the
// License, or (at your option) any later version. This program is distributed in the hope that it
// will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License (LICENSE in the repository
// root) for more details.
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Reflection;
using System.Text;
using System.Windows.Forms;

[assembly: AssemblyTitle("Wizardry DOSBox-X Launcher")]
[assembly: AssemblyDescription("Starts Windows applications directly from a declarative configuration file.")]
[assembly: AssemblyCompany("tamanegi_taro")]
[assembly: AssemblyProduct("Wizardry DOSBox-X Launcher")]
[assembly: AssemblyCopyright("Copyright (C) 2026 tamanegi_taro. GPL-2.0-or-later")]
[assembly: AssemblyVersion("2.2.0.0")]
[assembly: AssemblyFileVersion("2.2.0.0")]

internal static class Launcher
{
    private const long MaximumConfigurationBytes = 65536;
    private const int MaximumLineLength = 8000;

    [STAThread]
    private static int Main()
    {
        string executablePath = Application.ExecutablePath;
        string name = Path.GetFileNameWithoutExtension(executablePath);
        string directory = Path.GetDirectoryName(executablePath);
        string configPath = Path.Combine(directory, "Config", name + ".conf");

        try
        {
            List<ConfigurationSection> sections = ReadConfiguration(configPath);
            foreach (ConfigurationSection section in sections)
            {
                if (section.Kind == SectionKind.Message)
                {
                    ShowConfiguredMessage(name, section);
                    continue;
                }

                LaunchResult result = LaunchProgram(directory, section);
                if (result.ExitCode.HasValue && result.ExitCode.Value != 0)
                {
                    // The launched game may return a non-zero code during normal shutdown.
                    // Preserve the exit code and stop processing, but do not display a dialog.
                    // Launcher/configuration/start failures are still reported by catch(Exception).
                    return result.ExitCode.Value;
                }
            }
            return 0;
        }
        catch (Exception exception)
        {
            ShowError(name, exception.Message + "\r\n\r\n設定ファイル:\r\n" + configPath);
            return 1;
        }
    }

    private static LaunchResult LaunchProgram(string launcherDirectory, ConfigurationSection section)
    {
        EnsureAllowedKeys(section, "Executable", "Arguments", "WorkingDirectory", "Wait");
        string configuredExecutable = Required(section, "Executable");
        string executable = ResolvePath(launcherDirectory, configuredExecutable);
        string executableName = Path.GetFileName(executable);

        if (!String.Equals(Path.GetExtension(executable), ".exe", StringComparison.OrdinalIgnoreCase))
            throw At(section, "Executableには.exeファイルを指定してください。");
        if (!File.Exists(executable))
            throw At(section, executableName + "が見つかりません。\r\n" + executable);

        string workingDirectory = Optional(section, "WorkingDirectory", launcherDirectory);
        workingDirectory = ResolvePath(launcherDirectory, workingDirectory);
        if (!Directory.Exists(workingDirectory))
            throw At(section, "作業フォルダーが見つかりません。\r\n" + workingDirectory);

        ProcessStartInfo startInfo = new ProcessStartInfo();
        startInfo.FileName = executable;
        startInfo.Arguments = Expand(Optional(section, "Arguments", ""));
        startInfo.WorkingDirectory = workingDirectory;
        // Start the configured executable directly. No command shell,
        // scripts, hidden windows, temporary files, or output interception.
        startInfo.UseShellExecute = true;
        bool wait = ParseBoolean(section, "Wait", true);

        using (Process process = Process.Start(startInfo))
        {
            if (process == null) throw At(section, executableName + "を起動できませんでした。");
            if (!wait) return new LaunchResult(executableName, null);
            process.WaitForExit();
            return new LaunchResult(executableName, process.ExitCode);
        }
    }

    private static bool ParseBoolean(ConfigurationSection section, string key, bool fallback)
    {
        string value;
        if (!section.Values.TryGetValue(key, out value)) return fallback;
        bool result;
        if (!Boolean.TryParse(value, out result))
            throw At(section, key + "はtrueまたはfalseで指定してください。");
        return result;
    }

    private static void ShowConfiguredMessage(string fallbackName, ConfigurationSection section)
    {
        EnsureAllowedKeys(section, "Title", "Text", "Icon");
        string title = Optional(section, "Title", fallbackName + " - 動作確認");
        string message = Required(section, "Text");
        string iconName = Optional(section, "Icon", "Information");
        MessageBoxIcon icon;
        if (String.Equals(iconName, "Information", StringComparison.OrdinalIgnoreCase)) icon = MessageBoxIcon.Information;
        else if (String.Equals(iconName, "Warning", StringComparison.OrdinalIgnoreCase)) icon = MessageBoxIcon.Warning;
        else if (String.Equals(iconName, "Error", StringComparison.OrdinalIgnoreCase)) icon = MessageBoxIcon.Error;
        else if (String.Equals(iconName, "None", StringComparison.OrdinalIgnoreCase)) icon = MessageBoxIcon.None;
        else throw At(section, "IconはInformation、Warning、Error、Noneのいずれかにしてください。");
        MessageBox.Show(message, title, MessageBoxButtons.OK, icon);
    }

    private static List<ConfigurationSection> ReadConfiguration(string path)
    {
        if (!File.Exists(path))
            throw new FileNotFoundException("対応する設定ファイルが見つかりません。\r\nEXEと同じフォルダーにConfigフォルダーを置いてください。");
        if (new FileInfo(path).Length > MaximumConfigurationBytes)
            throw new InvalidDataException("設定ファイルが大きすぎます。64KB以下にしてください。");

        string text = File.ReadAllText(path, new UTF8Encoding(false, true));
        if (text.IndexOf('\0') >= 0)
            throw new InvalidDataException("設定ファイルに使用できない文字が含まれています。");

        List<ConfigurationSection> sections = new List<ConfigurationSection>();
        HashSet<string> names = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        ConfigurationSection current = null;
        string[] lines = text.Replace("\r\n", "\n").Replace('\r', '\n').Split('\n');
        for (int index = 0; index < lines.Length; index++)
        {
            string raw = lines[index];
            int lineNumber = index + 1;
            if (raw.Length > MaximumLineLength)
                throw new InvalidDataException("行" + lineNumber + ": 8,000文字を超えています。");
            string line = raw.Trim();
            if (line.Length == 0 || line.StartsWith("#", StringComparison.Ordinal)
                || line.StartsWith(";", StringComparison.Ordinal)) continue;

            if (line.StartsWith("[", StringComparison.Ordinal) && line.EndsWith("]", StringComparison.Ordinal))
            {
                string sectionName = line.Substring(1, line.Length - 2).Trim();
                SectionKind kind = ParseSectionKind(sectionName, lineNumber);
                if (!names.Add(sectionName))
                    throw new InvalidDataException("行" + lineNumber + ": 同じセクション名が重複しています。");
                current = new ConfigurationSection(sectionName, kind, lineNumber);
                sections.Add(current);
                continue;
            }

            if (current == null)
                throw new InvalidDataException("行" + lineNumber + ": 設定値の前に[Message]または[Launch]が必要です。");
            int separator = line.IndexOf('=');
            if (separator <= 0)
                throw new InvalidDataException("行" + lineNumber + ": 設定は名前=値の形式で記入してください。");
            string key = line.Substring(0, separator).Trim();
            string value = line.Substring(separator + 1).Trim();
            if (key.Length == 0)
                throw new InvalidDataException("行" + lineNumber + ": 設定名が空です。");
            if (value.IndexOf('\0') >= 0)
                throw new InvalidDataException("行" + lineNumber + ": 使用できない文字が含まれています。");
            if (current.Values.ContainsKey(key))
                throw new InvalidDataException("行" + lineNumber + ": 同じ設定名が重複しています: " + key);
            current.Values.Add(key, value);
        }

        if (sections.Count == 0)
            throw new InvalidDataException("設定ファイルに[Message]または[Launch]セクションがありません。");
        return sections;
    }

    private static SectionKind ParseSectionKind(string name, int lineNumber)
    {
        if (String.Equals(name, "Message", StringComparison.OrdinalIgnoreCase)) return SectionKind.Message;
        if (String.Equals(name, "Launch", StringComparison.OrdinalIgnoreCase)) return SectionKind.Launch;
        if (name.StartsWith("Launch ", StringComparison.OrdinalIgnoreCase))
        {
            int number;
            if (Int32.TryParse(name.Substring(7).Trim(), out number) && number > 0) return SectionKind.Launch;
        }
        throw new InvalidDataException("行" + lineNumber + ": 使用できるセクションは[Message]、[Launch]、[Launch N]です。");
    }

    private static string ResolvePath(string baseDirectory, string configuredPath)
    {
        string expanded = Expand(configuredPath);
        if (!Path.IsPathRooted(expanded)) expanded = Path.Combine(baseDirectory, expanded);
        return Path.GetFullPath(expanded);
    }

    private static string Expand(string value)
    {
        return Environment.ExpandEnvironmentVariables(value);
    }

    private static string Required(ConfigurationSection section, string key)
    {
        string value;
        if (!section.Values.TryGetValue(key, out value) || String.IsNullOrWhiteSpace(value))
            throw At(section, key + "が必要です。");
        return value;
    }

    private static string Optional(ConfigurationSection section, string key, string fallback)
    {
        string value;
        return section.Values.TryGetValue(key, out value) ? value : fallback;
    }

    private static void EnsureAllowedKeys(ConfigurationSection section, params string[] allowed)
    {
        HashSet<string> set = new HashSet<string>(allowed, StringComparer.OrdinalIgnoreCase);
        foreach (string key in section.Values.Keys)
            if (!set.Contains(key)) throw At(section, "未対応の設定名です: " + key);
    }

    private static InvalidDataException At(ConfigurationSection section, string message)
    {
        return new InvalidDataException("[" + section.Name + "]（行" + section.LineNumber + "）: " + message);
    }

    private static void ShowError(string name, string message)
    {
        MessageBox.Show(message, name + " - 起動エラー", MessageBoxButtons.OK, MessageBoxIcon.Error);
    }

    private enum SectionKind { Message, Launch }

    private sealed class LaunchResult
    {
        internal readonly string ProgramName;
        internal readonly int? ExitCode;

        internal LaunchResult(string programName, int? exitCode)
        {
            ProgramName = programName;
            ExitCode = exitCode;
        }
    }

    private sealed class ConfigurationSection
    {
        internal readonly string Name;
        internal readonly SectionKind Kind;
        internal readonly int LineNumber;
        internal readonly Dictionary<string, string> Values =
            new Dictionary<string, string>(StringComparer.OrdinalIgnoreCase);

        internal ConfigurationSection(string name, SectionKind kind, int lineNumber)
        {
            Name = name;
            Kind = kind;
            LineNumber = lineNumber;
        }
    }
}
