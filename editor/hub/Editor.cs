using System;
using System.Drawing;
using System.IO;
using System.Diagnostics;
using System.Linq;
using System.Windows.Forms;

namespace Fadub {
    internal sealed class Editor : StudioForm {
        readonly Scene scene;
        readonly MapView map;
        readonly PropertyGrid inspector=new PropertyGrid {Dock=DockStyle.Fill,HelpVisible=false,ToolbarVisible=false,PropertySort=PropertySort.NoSort};
        readonly ListBox objects=new ListBox {Dock=DockStyle.Fill,BorderStyle=BorderStyle.None,IntegralHeight=false};
        readonly TreeView files=new TreeView{Dock=DockStyle.Fill,BackColor=PanelColor,ForeColor=Color.Gainsboro,BorderStyle=BorderStyle.None,LineColor=Color.SlateGray,ItemHeight=22};
        readonly Label status=new Label{Dock=DockStyle.Bottom,Height=26,AutoEllipsis=true,ForeColor=Color.Aquamarine};
        bool dirty;
        Process running;
        System.Threading.EventWaitHandle stopSignal;
        bool compiling;
        Button play;
        string TitleText { get { return Path.GetFileName(scene.DirectoryPath)+" — Fadub Editor"+(dirty?" *":""); } }
        public Editor(Scene data) {
            scene=data; Text=TitleText; ClientSize=new Size(1160,760); MinimumSize=new Size(890,590);
            BackColor=Color.FromArgb(19,26,32);
            var layout=new TableLayoutPanel {Dock=DockStyle.Fill,ColumnCount=3,RowCount=3,Padding=new Padding(12)};
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute,166));
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent,100));
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute,216));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute,68));layout.RowStyles.Add(new RowStyle(SizeType.Percent,100));
            layout.RowStyles.Add(new RowStyle(SizeType.Absolute,174));
            Controls.Add(layout);
            var bar=new Panel {Dock=DockStyle.Fill,BackColor=Color.FromArgb(32,64,61),Padding=new Padding(16,8,12,8),Margin=new Padding(3,0,3,10)};
            Corners.Apply(bar,14);
            var tools=new FlowLayoutPanel {AutoSize=true,Dock=DockStyle.Right,WrapContents=false};
            play=ActionButton("▶ Играть",delegate {if(running!=null)stopSignal.Set();else Compile(true);});
            tools.Controls.Add(play);
            tools.Controls.Add(ActionButton("Собрать",delegate {Compile(false);}));
            tools.Controls.Add(ActionButton("Сохранить",delegate {Save();}));
            var paint=ActionButton("+ Тайл",delegate {
                map.Painting=!map.Painting;
                map.Cursor=map.Painting?Cursors.Cross:Cursors.Default;
                status.Text=map.Painting?"Щёлкните по свободной клетке. Повторное нажатие отключит кисть.":"Выбор тайла";
            });
            paint.Click+=delegate {paint.Text=map.Painting?"✓ Кисть":"+ Тайл";};
            tools.Controls.Add(paint);
            tools.Controls.Add(ActionButton("Удалить тайл",delegate{RemoveTile();}));
            var caption=Heading(Path.GetFileName(scene.DirectoryPath));caption.Dock=DockStyle.Fill;caption.AutoEllipsis=true;
            bar.Controls.Add(caption);bar.Controls.Add(tools);layout.Controls.Add(bar,0,0);layout.SetColumnSpan(bar,3);
            objects.BackColor=PanelColor;objects.ForeColor=Color.Gainsboro;objects.DrawMode=DrawMode.OwnerDrawFixed;objects.ItemHeight=28;
            objects.DrawItem+=delegate(object sender,DrawItemEventArgs e){
                if(e.Index<0)return;
                Tile tile=(Tile)objects.Items[e.Index];
                using(var brush=new SolidBrush((e.State&DrawItemState.Selected)!=0?Accent:PanelColor))e.Graphics.FillRectangle(brush,e.Bounds);
                using(var brush=new SolidBrush(tile.Tint))e.Graphics.FillEllipse(brush,e.Bounds.Left+8,e.Bounds.Top+9,10,10);
                var rect=new Rectangle(e.Bounds.Left+26,e.Bounds.Top,e.Bounds.Width-28,e.Bounds.Height);
                TextRenderer.DrawText(e.Graphics,tile.ToString(),objects.Font,rect,Color.WhiteSmoke,TextFormatFlags.VerticalCenter|TextFormatFlags.Left);
                e.DrawFocusRectangle();
            };
            objects.Items.AddRange(scene.Tiles.ToArray());map=new MapView(scene);
            inspector.ViewBackColor=PanelColor;inspector.ViewForeColor=Color.WhiteSmoke;
            inspector.LineColor=Color.FromArgb(53,66,74);inspector.ViewBorderColor=PanelColor;
            layout.Controls.Add(Pane("Объекты","Тайлы сцены",objects),0,1);
            layout.Controls.Add(Pane("Сцена",scene.ViewName,map),1,1);
            var selection=new Label {Dock=DockStyle.Top,Height=29,ForeColor=Color.FromArgb(145,218,191)};
            var properties=new Panel {Dock=DockStyle.Fill};properties.Controls.Add(inspector);properties.Controls.Add(selection);
            layout.Controls.Add(Pane("Инспектор","Свойства тайла",properties),2,1);
            var browser=new Panel{Dock=DockStyle.Fill,Padding=new Padding(12,6,12,4),Margin=new Padding(3,8,3,0),BackColor=PanelColor};
            Corners.Apply(browser,14);
            var projectTools=new FlowLayoutPanel{Dock=DockStyle.Right,Width=170,FlowDirection=FlowDirection.TopDown,WrapContents=false};
            projectTools.Controls.Add(ActionButton("Скрипт C#",delegate{try{EditFile(GameBuilder.EnsureScript(scene.DirectoryPath));RefreshFiles();}catch(Exception ex){Report(ex);}}));
            projectTools.Controls.Add(ActionButton("Папка проекта",delegate{try{Process.Start(scene.DirectoryPath);}catch(Exception ex){Report(ex);}}));
            projectTools.Controls.Add(ActionButton("Обновить",delegate{RefreshFiles();}));
            browser.Controls.Add(files);browser.Controls.Add(Heading("Проект"));browser.Controls.Add(projectTools);browser.Controls.Add(status);
            layout.Controls.Add(browser,0,2);layout.SetColumnSpan(browser,3);
            files.NodeMouseDoubleClick+=delegate(object sender,TreeNodeMouseClickEventArgs e){
                string path=(string)e.Node.Tag;
                if(File.Exists(path))EditFile(path);
            };
            files.BeforeExpand+=delegate(object sender,TreeViewCancelEventArgs e){
                if(e.Node.Nodes.Count==1 && e.Node.Nodes[0].Tag==null)Populate(e.Node.Nodes,(string)e.Node.Tag);
            };
            RefreshFiles();
            status.Text="Двойной щелчок открывает файл. F5 запускает игру.";
            map.Place=PlaceTile;
            map.Pick=delegate(Tile t){ objects.SelectedItem=t; };
            objects.SelectedIndexChanged+=delegate {
                map.Selected=(Tile)objects.SelectedItem; inspector.SelectedObject=map.Selected; selection.Text=map.Selected==null?"":map.Selected.ToString(); map.Invalidate();
            };
            objects.SelectedIndex=scene.Tiles.Count/2;
            inspector.PropertyValueChanged+=delegate {Changed();};
            FormClosing+=delegate(object sender,FormClosingEventArgs e) {
                if(compiling){e.Cancel=true;return;}
                if (!dirty) return;
                var result=MessageBox.Show(this,"Сохранить изменения сцены?",Text,MessageBoxButtons.YesNoCancel);
                e.Cancel=result==DialogResult.Cancel || (result==DialogResult.Yes && !Save());
            };
        }
        void EditFile(string path){
            try { Process.Start(Path.Combine(Environment.SystemDirectory,"notepad.exe"),"\""+path+"\""); }
            catch(Exception ex){Report(ex);}
        }
        void Populate(TreeNodeCollection nodes,string folder){
            nodes.Clear();
            try{
                foreach(string path in Directory.GetDirectories(folder)){
                    var node=nodes.Add(Path.GetFileName(path));node.Tag=path;node.ForeColor=Color.Aquamarine;
                    node.Nodes.Add("…");
                }
                foreach(string path in Directory.GetFiles(folder)){
                    var node=nodes.Add(Path.GetFileName(path));node.Tag=path;
                }
            }catch(Exception ex){status.Text=ex.Message;}
        }
        void RefreshFiles(){
            Populate(files.Nodes,scene.DirectoryPath);
            foreach(TreeNode node in files.Nodes)if(node.Text=="Scripts")node.Expand();
        }
        void Changed(){
            dirty=true;Text=TitleText;objects.Invalidate();map.Fit();status.Text="Изменения не сохранены";
        }
        void PlaceTile(int x,int y){
            var existing=scene.Tiles.FirstOrDefault(t=>t.X==x && t.Y==y);
            if(existing!=null){objects.SelectedItem=existing;status.Text="Клетка занята. Выберите свободное место.";return;}
            Tile tile=scene.Iso?(Tile)new IslandTile{Height=16}:new Tile();
            tile.X=x;tile.Y=y;tile.Tint=map.Selected==null?Color.SeaGreen:map.Selected.Tint;
            int index=scene.Tiles.FindIndex(t=>t.Y>y || (t.Y==y && t.X>x));
            if(index<0)index=scene.Tiles.Count;
            scene.Tiles.Insert(index,tile);objects.Items.Insert(index,tile);objects.SelectedItem=tile;Changed();
        }
        void RemoveTile(){
            if(map.Selected==null)return;
            if(scene.Tiles.Count==1){status.Text="В сцене нужен хотя бы один тайл.";return;}
            int index=objects.SelectedIndex;
            scene.Tiles.RemoveAt(index);objects.Items.RemoveAt(index);
            objects.SelectedIndex=Math.Min(index,objects.Items.Count-1);Changed();
        }
        async void Compile(bool launch){
            if(compiling)return;
            if(running!=null){status.Text="Перед сборкой остановите игру.";return;}
            if(dirty && !Save())return;
            try{
                compiling=true;Controls[0].Enabled=false;
                UseWaitCursor=true;status.Text="Сборка C#…";status.Refresh();
                string path=await System.Threading.Tasks.Task.Run(()=>GameBuilder.Build(scene));RefreshFiles();status.Text="Готово   •   "+path;
                if(!launch)return;
                var start=new ProcessStartInfo(path){WorkingDirectory=scene.DirectoryPath,UseShellExecute=false};
                string signalName="FadubStop"+Guid.NewGuid().ToString("N");
                stopSignal=new System.Threading.EventWaitHandle(false,System.Threading.EventResetMode.ManualReset,signalName);
                start.EnvironmentVariables["FADUB_STOP_EVENT"]=signalName;
                try{running=Process.Start(start);}catch{stopSignal.Dispose();throw;}
                play.Text="■ Стоп";status.Text="Игра запущена   •   WASD или стрелки   •   Esc для выхода";
                var timer=new Timer{Interval=250};
                timer.Tick+=delegate{
                    if(!running.HasExited)return;
                    timer.Dispose();stopSignal.Dispose();running.Dispose();running=null;play.Text="▶ Играть";status.Text="Игра остановлена";
                };
                FormClosedEventHandler cleanup=delegate{
                    timer.Dispose();
                    if(running!=null){stopSignal.Set();stopSignal.Dispose();running.Dispose();}
                };
                FormClosed+=cleanup;
                timer.Tick+=delegate{if(running==null)FormClosed-=cleanup;};
                timer.Start();
            }catch(Exception ex){status.Text="Ошибка сборки или запуска";Report(ex);}
            finally{UseWaitCursor=false;compiling=false;Controls[0].Enabled=true;}
        }
        static Label Heading(string text){
            return new Label {Text=text,Height=30,Dock=DockStyle.Top,TextAlign=ContentAlignment.MiddleLeft,Font=new Font("Segoe UI",13,FontStyle.Bold)};
        }
        static Panel Pane(string title,string subtitle,Control content){
            var panel=new Panel{Dock=DockStyle.Fill,BackColor=PanelColor,Padding=new Padding(10),Margin=new Padding(3,0,3,0)};
            Corners.Apply(panel,14);
            var note=new Label{Text=subtitle,Height=28,Dock=DockStyle.Top,ForeColor=Color.Silver};
            panel.Controls.Add(content);panel.Controls.Add(note);panel.Controls.Add(Heading(title));return panel;
        }
        bool Save() {
            try { scene.Save(); dirty=false; Text=TitleText; status.Text="Сцена сохранена"; return true; }
            catch(Exception ex) {Report(ex); return false;}
        }
        protected override bool ProcessCmdKey(ref Message msg, Keys key) {
            if(compiling)return true;
            if(key==Keys.F5){play.PerformClick();return true;}
            if (key==(Keys.Control|Keys.S)) {Save(); return true;}
            return base.ProcessCmdKey(ref msg,key);
        }
    }
}





