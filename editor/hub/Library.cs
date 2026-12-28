using System;
using System.IO;
using System.Linq;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Diagnostics;
using System.Collections.Generic;
using System.Windows.Forms;

namespace Fadub {
    internal sealed class Banner : Panel {
        public Banner() { DoubleBuffered=true; ResizeRedraw=true; }
        protected override void OnPaint(PaintEventArgs e) {
            var g=e.Graphics;
            using(var gradient=new LinearGradientBrush(ClientRectangle,Color.FromArgb(22,63,64),Color.FromArgb(34,90,78),0f))
                g.FillRectangle(gradient,ClientRectangle);
            g.SmoothingMode=SmoothingMode.AntiAlias;
            int side=15;
            for(int y=0;y<7;y++) for(int x=0;x<7;x++) {
                int distance=(x-3)*(x-3)+(y-3)*(y-3);
                if(distance>12)continue;
                int h=distance<4?30:distance<9?20:10;
                int cx=Width-130+(x-y)*side, cy=Height/2+(x+y-6)*8-h+12;
                var top=new Point(cx,cy-8);var right=new Point(cx+side,cy);var bottom=new Point(cx,cy+8);var left=new Point(cx-side,cy);
                using(var brush=new SolidBrush(Color.FromArgb(83+h*2,139+h*2,126+h))) g.FillPolygon(brush,new[]{top,right,bottom,left});
                g.FillPolygon(Brushes.DarkSlateGray,new[]{left,bottom,new Point(cx,bottom.Y+h),new Point(left.X,cy+h)});
                g.FillPolygon(Brushes.SeaGreen,new[]{right,bottom,new Point(cx,bottom.Y+h),new Point(right.X,cy+h)});
            }
            base.OnPaint(e);
        }
    }
    internal sealed class Hub : StudioForm {
        readonly string history=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"Fadub","projects.txt");
        readonly Panel body=new Panel {Dock=DockStyle.Fill,Padding=new Padding(28)};
        readonly Button projects, tools;
        readonly Color surface=Color.FromArgb(31,40,47);
        readonly DependencyView dependencies;
        readonly Button install,check;
        Process job;
        public Hub() {
            Text="Fadub Hub"; ClientSize=new Size(930,560); MinimumSize=new Size(850,575);
            BackColor=Color.FromArgb(21,28,34);
            var rail=new FlowLayoutPanel {Width=178,Dock=DockStyle.Left,FlowDirection=FlowDirection.TopDown,WrapContents=false,BackColor=surface,Padding=new Padding(12,21,8,0)};
            var brand=Title("FaDUB",21); brand.ForeColor=Color.FromArgb(142,226,194); brand.Margin=new Padding(7,0,0,36);rail.Controls.Add(brand);
            projects=ActionButton("Проекты",delegate {Projects();}); tools=ActionButton("Зависимости",delegate {Dependencies();});
            foreach(var button in new[]{projects,tools}) {button.AutoSize=false;button.Size=new Size(148,39);button.TextAlign=ContentAlignment.MiddleLeft;rail.Controls.Add(button);}
            install=ActionButton("Установить недостающие",delegate {Run(true);});
            check=ActionButton("Проверить",delegate {Run(false);});
            dependencies=new DependencyView(install,check); Controls.Add(body);Controls.Add(rail); Projects();
            FormClosing+=delegate(object sender,FormClosingEventArgs e){if(job!=null){e.Cancel=true;MessageBox.Show(this,"Дождитесь завершения операции.","Зависимости");}};
        }
        Label Title(string value,float size) {return new Label {Text=value,Font=new Font("Segoe UI",size,FontStyle.Bold),AutoSize=true,BackColor=Color.Transparent};}
        void Page(bool library) {
            body.Controls.Clear(); projects.BackColor=library?Accent:surface; tools.BackColor=library?surface:Accent;
        }
        IEnumerable<string> Paths() {return File.Exists(history)?File.ReadAllLines(history).Where(s=>s.Length>0):Enumerable.Empty<string>();}
        void Edit(Scene scene) {
            var paths=new[]{scene.DirectoryPath}.Concat(Paths()).Distinct(StringComparer.OrdinalIgnoreCase).Take(100).ToArray();
            Directory.CreateDirectory(Path.GetDirectoryName(history));File.WriteAllLines(history,paths);
            using(var editor=new Editor(scene)){Hide();try{editor.ShowDialog();}finally{Show();Projects();}}
        }
        void Open(string path){try{Edit(Scene.Open(path));}catch(Exception ex){Report(ex);}}
        void Projects() {
            Page(true);
            var hero=new Banner {Dock=DockStyle.Top,Height=138};
            Corners.Apply(hero,20);var title=Title("Проекты",28);title.Location=new Point(20,14);hero.Controls.Add(title);
            var create=ActionButton("+   Новый проект",delegate {
                using(var dialog=new CreateProject()) if(dialog.ShowDialog(this)==DialogResult.OK)try{Edit(dialog.Result);}catch(Exception ex){Report(ex);}
            });
            var actions=new FlowLayoutPanel {
                Location=new Point(24,79), AutoSize=true, AutoSizeMode=AutoSizeMode.GrowAndShrink,
                WrapContents=false, BackColor=Color.Transparent
            };
            create.Margin=new Padding(0,0,12,0);
            actions.Controls.Add(create);
            var open=ActionButton("Открыть папку…",delegate {
                using(var d=new FolderBrowserDialog {Description="Выберите папку проекта FaDUB"})
                    if(d.ShowDialog(this)==DialogResult.OK) Open(d.SelectedPath);
            });
            open.BackColor=surface;open.Margin=Padding.Empty;actions.Controls.Add(open);hero.Controls.Add(actions);
            var heading=Title("Недавние проекты",15);heading.Dock=DockStyle.Top;heading.Padding=new Padding(0,22,0,12);
            var list=new FlowLayoutPanel {Dock=DockStyle.Fill,FlowDirection=FlowDirection.TopDown,WrapContents=false,AutoScroll=true};
            foreach(var path in Paths()){
                var card=new Panel {Height=65,BackColor=surface,Margin=new Padding(0,0,0,7),Cursor=Cursors.Hand};
                Corners.Apply(card,14);var label=Title(Path.GetFileName(path),12);label.Location=new Point(14,7);
                var location=new Label {Text=path,AutoEllipsis=true,ForeColor=Color.Silver,Location=new Point(16,35),Height=24};
                card.Controls.Add(label);card.Controls.Add(location);list.Controls.Add(card);
                EventHandler click=delegate {Open(path);};card.Click+=click;label.Click+=click;location.Click+=click;
                list.SizeChanged+=delegate {card.Width=Math.Max(200,list.ClientSize.Width-22);location.Width=card.Width-32;};
            }
            if(list.Controls.Count==0)list.Controls.Add(new Label {Text="Здесь появятся созданные и открытые проекты.",AutoSize=true,ForeColor=Color.Silver});
            body.Controls.Add(list);body.Controls.Add(heading);body.Controls.Add(hero);
        }
        void Dependencies(){
            Page(false);body.Controls.Add(dependencies);if(!dependencies.Started)Run(false);
        }
        void Run(bool apply){
            if(job!=null)return;
            dependencies.Begin(apply);install.Enabled=check.Enabled=false;
            try {
                string script=Path.Combine(Path.GetDirectoryName(typeof(Hub).Assembly.Location),"editor","hub","Dependencies.ps1");
                var info=new ProcessStartInfo("powershell.exe","-NoProfile -NonInteractive -ExecutionPolicy Bypass -File \""+script+"\""+" -HubEvents"+(apply?" -Install":""));
                info.UseShellExecute=false;info.CreateNoWindow=true;info.RedirectStandardOutput=info.RedirectStandardError=true;
                info.StandardOutputEncoding=info.StandardErrorEncoding=System.Text.Encoding.UTF8;
                var process=new Process {StartInfo=info};job=process;
                DataReceivedEventHandler line=delegate(object s,DataReceivedEventArgs e){if(e.Data!=null && e.Data.StartsWith("FADUB|",StringComparison.Ordinal))BeginInvoke((Action)delegate{dependencies.UpdateState(e.Data);});};
                process.OutputDataReceived+=line;process.ErrorDataReceived+=line;
                process.Start();process.BeginOutputReadLine();process.BeginErrorReadLine();
                System.Threading.Tasks.Task.Factory.StartNew(delegate{
                    process.WaitForExit();int code=process.ExitCode;
                    BeginInvoke((Action)delegate{dependencies.Finish(code);process.Dispose();job=null;check.Enabled=true;install.Enabled=!dependencies.Complete;});
                });
            }catch(Exception ex){job=null;install.Enabled=check.Enabled=true;dependencies.UpdateState("FADUB|error|"+ex.Message);}
        }
    }
}


