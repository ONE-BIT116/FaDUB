using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Text;
using System.Text.RegularExpressions;

namespace Fadub {
    internal enum SceneKind { TopDown, Side, Island }
    internal class Scene {
        internal readonly List<Tile> Tiles = new List<Tile>();
        internal SceneKind Kind;
        internal bool Iso { get { return Kind==SceneKind.Island; } }
        internal string ViewName { get { return Iso?"2.5D · Остров":Kind==SceneKind.Side?"2D · Вид сбоку":"2D · Вид сверху"; } }
        internal string DirectoryPath;
        string original;
        const string Begin = "// tiles begin\n";
        const string End = "// tiles end";

        internal static string Resource(string name) {
            using (var stream = Assembly.GetExecutingAssembly().GetManifestResourceStream(name))
            using (var reader = new StreamReader(stream)) return Normalize(reader.ReadToEnd());
        }
        static string Normalize(string s) { return s.Replace("\r\n","\n"); }
        static Scene Default(SceneKind kind) {
            var scene = new Scene { Kind = kind };
            bool iso = scene.Iso;
            int w = iso ? 4 : 8, h = iso ? 4 : 5;
            for (int y = -h; y <= h; y++) for (int x = -w; x <= w; x++) {
                if (kind==SceneKind.Side) {
                    int ground = x < -5 ? 2 : x > 4 ? 1 : 3;
                    bool platform = (y==-1 && x>=-5 && x<=-2) || (y==-3 && x>=1 && x<=4);
                    if (y<ground && !platform) continue;
                    Color soil=(x+y)%2==0?Color.FromArgb(141,90,66):Color.FromArgb(126,79,63);
                    var tint=platform?Color.FromArgb(215,166,97):y==ground?Color.FromArgb(104,182,124):soil;
                    scene.Tiles.Add(new Tile { X=x,Y=y,Tint=tint });
                    continue;
                }
                int radius = x*x+y*y;
                int height = radius <= 4 ? 48 : radius <= 12 ? 32 : 16;
                Tile tile = iso ? (Tile)new IslandTile { Height = height } : new Tile();
                tile.X = x; tile.Y = y;
                tile.Tint = iso ? Color.FromArgb(92,112+height,115) :
                    x != 0 ? Color.FromArgb(67,140+8*((x+y+20)%2),107) :
                    y == 0 ? Color.FromArgb(210,154,88) : Color.FromArgb(62,153,191);
                scene.Tiles.Add(tile);
            }
            return scene;
        }
        string Rows() {
            return string.Join("\n", Tiles.Select(t => string.Format("    {{{0},{1},{2},{3},{4},{5}}},",
                t.X,t.Y,t.Elevation,t.Tint.R,t.Tint.G,t.Tint.B)));
        }
        string Header() {
            return Resource("editable.h").Replace("@MODE@",Iso?"2.5D":Kind==SceneKind.Side?"2D-Side":"2D")
                .Replace("@ISO@",Iso?"true":"false").Replace("@TILES@",Rows());
        }
        internal static Scene Create(string parent, string name, SceneKind kind) {
            name = name.Trim();
            if (name.Length == 0 || name.EndsWith(".") || name.IndexOfAny(Path.GetInvalidFileNameChars()) >= 0 ||
                Regex.IsMatch(name, @"^(CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(\.|$)",RegexOptions.IgnoreCase))
                throw new IOException("Введите допустимое имя проекта.");
            if (!Directory.Exists(parent)) throw new IOException("Выберите существующую папку.");
            var target = Path.Combine(parent,name);
            if (Directory.Exists(target) || File.Exists(target)) throw new IOException("Это имя уже занято.");
            string engine = AppDomain.CurrentDomain.BaseDirectory.TrimEnd(Path.DirectorySeparatorChar);
            if (!File.Exists(Path.Combine(engine,"engine","core","CMakeLists.txt")))
                throw new IOException("Поместите Fadub Hub.exe в корневую папку движка.");
            var stage = Path.Combine(parent,Guid.NewGuid().ToString());
            var scene = Default(kind);
            try {
                string src = Directory.CreateDirectory(Path.Combine(stage,"src")).FullName;
                File.WriteAllText(Path.Combine(src,"scene.h"),scene.Header());
                string title = string.Concat(Encoding.UTF8.GetBytes(name).Select(b => "\\x"+b.ToString("X2")));
                File.WriteAllText(Path.Combine(src,"main.cpp"),Resource("main.cpp").Replace("@TITLE@",title));
                File.WriteAllText(Path.Combine(stage,"CMakeLists.txt"),Resource("CMakeLists.txt")
                    .Replace("@ENGINE@",engine.Replace('\\','/').Replace("$","\\$")));
                GameBuilder.EnsureScript(stage);
                Directory.Move(stage,target);
            } finally { if (Directory.Exists(stage)) Directory.Delete(stage,true); }
            return Open(target);
        }
        internal static Scene Open(string dir) {
            var source = File.ReadAllText(Path.Combine(dir,"src","scene.h"));
            var data = Normalize(source);
            Scene scene;
            if (data.Trim() == Resource("2D.h").Trim()) scene = Default(SceneKind.TopDown);
            else if (data.Trim() == Resource("2.5D.h").Trim()) scene = Default(SceneKind.Island);
            else {
                if (!Regex.IsMatch(data,@"(?m)^// Fadub scene (2D|2D-Side|2\.5D)$"))
                    throw new IOException("Редактор поддерживает сцены из шаблонов Fadub Hub.");
                scene = new Scene { Kind = data.Contains("// Fadub scene 2.5D\n") ? SceneKind.Island : data.Contains("// Fadub scene 2D-Side\n") ? SceneKind.Side : SceneKind.TopDown };
                int start = data.IndexOf(Begin,StringComparison.Ordinal);
                int end = data.IndexOf(End,StringComparison.Ordinal);
                if (start < 0 || end <= start+Begin.Length) throw new IOException("Не найдена таблица тайлов.");
                var rows = data.Substring(start+Begin.Length,end-start-Begin.Length).Trim().Split('\n');
                foreach (var row in rows) {
                    var match = Regex.Match(row,@"^\s*\{(-?\d+),(-?\d+),(\d+),(\d+),(\d+),(\d+)\},\s*$");
                    if (!match.Success) throw new IOException("Не удалось прочитать строку карты.");
                    var n = match.Groups.Cast<Group>().Skip(1).Select(g=>int.Parse(g.Value)).ToArray();
                    Tile tile = scene.Iso ? (Tile)new IslandTile { Height=n[2] } : new Tile();
                    tile.X=n[0]; tile.Y=n[1]; tile.Tint=Color.FromArgb(n[3],n[4],n[5]);
                    scene.Tiles.Add(tile);
                }
            }
            scene.original=source; scene.DirectoryPath=dir;
            return scene;
        }
        internal void Save() {
            string path=Path.Combine(DirectoryPath,"src","scene.h");
            if (File.ReadAllText(path)!=original) throw new IOException("Файл сцены изменился на диске. Откройте проект заново.");
            string data=Normalize(original);
            int start=data.IndexOf(Begin,StringComparison.Ordinal);
            string next=start<0 ? Header() : data.Substring(0,start+Begin.Length)+Rows()+"\n"+data.Substring(data.IndexOf(End,StringComparison.Ordinal));
            string temp=path+"."+Guid.NewGuid().ToString();
            try {
                File.WriteAllText(temp,next);
                File.Replace(temp,path,null);
                original=next;
            } finally { if (File.Exists(temp)) File.Delete(temp); }
        }
    }
}

