using System;
using System.CodeDom.Compiler;
using System.Drawing;
using System.IO;
using System.Text;
using Microsoft.CSharp;

namespace Fadub {
    internal static class GameBuilder {
        internal static string EnsureScript(string root){
            string folder=Directory.CreateDirectory(Path.Combine(root,"Scripts")).FullName;
            string script=Path.Combine(folder,"Player.cs");
            if(!File.Exists(script)){
                using(var writer=new StreamWriter(new FileStream(script,FileMode.CreateNew,FileAccess.Write),Encoding.UTF8))
                    writer.Write(Scene.Resource("Player.cs"));
            }
            return script;
        }
        static string GameScene(Scene scene){
            var code=new StringBuilder("using System.Drawing; namespace Fadub { partial class Scene { internal bool Iso=");
            code.Append(scene.Iso?"true":"false").AppendLine("; internal Scene(){");
            foreach(var t in scene.Tiles){
                code.Append(scene.Iso?"Tiles.Add(new IslandTile { Height="+t.Elevation+",":"Tiles.Add(new Tile {");
                code.AppendFormat("X={0},Y={1},Tint=Color.FromArgb({2},{3},{4})",t.X,t.Y,t.Tint.R,t.Tint.G,t.Tint.B);
                code.AppendLine("});");
            }
            return code.AppendLine("}}}").ToString();
        }
        internal static string Build(Scene scene){
            string script=EnsureScript(scene.DirectoryPath);
            string output=Directory.CreateDirectory(Path.Combine(scene.DirectoryPath,"Build")).FullName;
            string target=Path.Combine(output,"Game.exe");
            string temp=Path.Combine(output,Guid.NewGuid().ToString("N")+".exe");
            try {
                var options=new CompilerParameters(new[]{"System.dll","System.Core.dll","System.Drawing.dll","System.Windows.Forms.dll"},temp);
                options.GenerateExecutable=true;
                options.CompilerOptions="/target:winexe /optimize+ /main:Fadub.Game";
                using(var provider=new CSharpCodeProvider()){
                    var sources=new System.Collections.Generic.List<string>{
                        Scene.Resource("Tile.cs"),Scene.Resource("MapView.cs"),Scene.Resource("Runtime.cs"),GameScene(scene)
                    };
                    foreach(string path in Directory.GetFiles(Path.GetDirectoryName(script),"*.cs",SearchOption.AllDirectories)){
                        sources.Add("#line 1 \""+Path.GetFileName(path)+"\"\n"+File.ReadAllText(path));
                    }
                    var result=provider.CompileAssemblyFromSource(options,sources.ToArray());
                    if(result.Errors.HasErrors){
                        var errors=new StringBuilder();
                        foreach(CompilerError error in result.Errors)
                            if(!error.IsWarning)errors.AppendLine(error.ToString());
                        throw new InvalidOperationException(errors.ToString());
                    }
                }
                if(File.Exists(target))File.Replace(temp,target,null);
                else File.Move(temp,target);
                return target;
            }finally{if(File.Exists(temp))File.Delete(temp);}
        }
    }
}
