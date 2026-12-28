using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Windows.Forms;

namespace Fadub {
    partial class Scene {
        internal readonly List<Tile> Tiles=new List<Tile>();
    }
    partial class Game : Form {
        readonly MapView map;
        readonly HashSet<Keys> keys=new HashSet<Keys>();
        readonly Timer timer=new Timer { Interval=16 };
        bool Down(Keys key) {return keys.Contains(key);}
        Game(){
            Text=Application.ProductName;
            ClientSize=new Size(960,600);
            StartPosition=FormStartPosition.CenterScreen;
            map=new MapView(new Scene()){Playing=true};
            Controls.Add(map);
            KeyPreview=true;
            KeyDown+=delegate(object sender,KeyEventArgs e){
                if(e.KeyCode==Keys.Escape)Close();
                else keys.Add(e.KeyCode);
            };
            KeyUp+=delegate(object sender,KeyEventArgs e){keys.Remove(e.KeyCode);};
            Deactivate+=delegate{keys.Clear();};
            map.Paint+=delegate(object sender,PaintEventArgs e){Draw(e.Graphics);};
            System.Threading.EventWaitHandle stop=null;
            string signal=Environment.GetEnvironmentVariable("FADUB_STOP_EVENT");
            if(!string.IsNullOrEmpty(signal) && !System.Threading.EventWaitHandle.TryOpenExisting(signal,out stop)){
                Shown+=delegate{Close();};
            }
            var clock=Stopwatch.StartNew();
            timer.Tick+=delegate{
                if(stop!=null && stop.WaitOne(0)){Close();return;}
                float dt=Math.Min(.1f,(float)clock.Elapsed.TotalSeconds);
                clock.Restart(); Update(dt); map.Invalidate();
            };
            timer.Start();
            FormClosed+=delegate{timer.Dispose();if(stop!=null)stop.Dispose();};
        }
        [STAThread] static void Main(){
            Application.EnableVisualStyles();
            Application.Run(new Game());
        }
    }
}

