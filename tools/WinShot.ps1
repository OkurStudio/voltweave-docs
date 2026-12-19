# Window helpers used to take the editor screenshots of the documentation (Windows only).
# Dot-source it:  . .\tools\WinShot.ps1
# Only windows of the process you name are touched. Nothing is installed.
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System;
using System.Text;
using System.Runtime.InteropServices;
using System.Collections.Generic;
public class WinApi {
  public delegate bool EnumProc(IntPtr h, IntPtr l);
  [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc p, IntPtr l);
  [DllImport("user32.dll")] public static extern int GetWindowText(IntPtr h, StringBuilder s, int n);
  [DllImport("user32.dll")] public static extern int GetWindowTextLength(IntPtr h);
  [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
  [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
  [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref POINT p);
  [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint flags);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
  [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int cmd);
  [DllImport("user32.dll")] public static extern bool MoveWindow(IntPtr h, int x, int y, int w, int hgt, bool repaint);
  [DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
  [DllImport("user32.dll")] public static extern void mouse_event(uint f, uint dx, uint dy, uint d, UIntPtr e);
  [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
  [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
  [StructLayout(LayoutKind.Sequential)] public struct POINT { public int X, Y; }
  public static List<IntPtr> ForProcess(uint pid) {
    var l = new List<IntPtr>();
    EnumWindows((h, p) => { uint q; GetWindowThreadProcessId(h, out q); if (q == pid && IsWindowVisible(h)) l.Add(h); return true; }, IntPtr.Zero);
    return l;
  }
  public static string Title(IntPtr h) { int n = GetWindowTextLength(h); var sb = new StringBuilder(n + 1); GetWindowText(h, sb, sb.Capacity); return sb.ToString(); }
}
"@
[void][WinApi]::SetProcessDPIAware()

function Get-UEWindows([int]$ProcessId) {
    [WinApi]::ForProcess([uint32]$ProcessId) | ForEach-Object {
        $r = New-Object WinApi+RECT; [void][WinApi]::GetWindowRect($_, [ref]$r)
        [pscustomobject]@{ Handle = $_; Title = [WinApi]::Title($_); X = $r.Left; Y = $r.Top; W = $r.Right - $r.Left; H = $r.Bottom - $r.Top }
    }
}
function Save-Window($Handle, [string]$Path) {
    $r = New-Object WinApi+RECT; [void][WinApi]::GetWindowRect($Handle, [ref]$r)
    $w = $r.Right - $r.Left; $h = $r.Bottom - $r.Top
    $bmp = New-Object System.Drawing.Bitmap $w, $h
    $g = [System.Drawing.Graphics]::FromImage($bmp); $dc = $g.GetHdc()
    [void][WinApi]::PrintWindow($Handle, $dc, 2); $g.ReleaseHdc($dc); $g.Dispose()
    $bmp.Save($Path, [System.Drawing.Imaging.ImageFormat]::Png); $bmp.Dispose()
    "$Path ${w}x${h}"
}
function Move-Window($Handle, $X, $Y, $W, $H) { [void][WinApi]::ShowWindow($Handle, 9); [void][WinApi]::MoveWindow($Handle, $X, $Y, $W, $H, $true) }
function Click-At($Handle, [int]$X, [int]$Y, [switch]$Right) {
    # X, Y are relative to the window's top-left corner
    $r = New-Object WinApi+RECT; [void][WinApi]::GetWindowRect($Handle, [ref]$r)
    [void][WinApi]::SetForegroundWindow($Handle); Start-Sleep -Milliseconds 200
    [void][WinApi]::SetCursorPos($r.Left + $X, $r.Top + $Y); Start-Sleep -Milliseconds 100
    if ($Right) { [WinApi]::mouse_event(8, 0, 0, 0, [UIntPtr]::Zero); [WinApi]::mouse_event(16, 0, 0, 0, [UIntPtr]::Zero) }
    else { [WinApi]::mouse_event(2, 0, 0, 0, [UIntPtr]::Zero); [WinApi]::mouse_event(4, 0, 0, 0, [UIntPtr]::Zero) }
}

Add-Type -AssemblyName System.Windows.Forms
function Send-Keys($Handle, [string]$Keys) { [void][WinApi]::SetForegroundWindow($Handle); Start-Sleep -Milliseconds 200; [System.Windows.Forms.SendKeys]::SendWait($Keys); Start-Sleep -Milliseconds 400 }

function Save-Crop([string]$Src, [string]$Dst, [int]$X, [int]$Y, [int]$W, [int]$H) {
    $b = [System.Drawing.Bitmap]::FromFile($Src); $r = New-Object System.Drawing.Rectangle $X, $Y, $W, $H
    $c = $b.Clone($r, $b.PixelFormat); $b.Dispose(); $c.Save($Dst, [System.Drawing.Imaging.ImageFormat]::Png); $c.Dispose(); "$Dst ${W}x${H}"
}

function Shot-Graph([int]$ProcessId, [string]$TitleLike, [string]$Out, [int]$W = 1920, [int]$H = 1080, [int]$TabX = 680, [switch]$NoHome) {
    # Frames the graph of an open Blueprint editor window and saves a crop of the graph area only.
    $win = Get-UEWindows $ProcessId | Where-Object Title -like $TitleLike | Select-Object -First 1
    Move-Window $win.Handle 0 0 $W $H; Start-Sleep -Seconds 1
    Click-At $win.Handle $TabX 117; Start-Sleep -Seconds 1
    Click-At $win.Handle 900 ($H - 200); Start-Sleep -Milliseconds 300
    if (-not $NoHome) { Send-Keys $win.Handle '{HOME}'; Start-Sleep -Seconds 1 }
    $tmp = [System.IO.Path]::GetTempFileName() + '.png'
    [void](Save-Window $win.Handle $tmp)
    Save-Crop $tmp $Out 296 165 ($W - 296 - 485) ($H - 165 - 45)
    Remove-Item $tmp
}

