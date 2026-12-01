$ErrorActionPreference = 'Stop'
$vfp = New-Object -ComObject VisualFoxPro.Application
try {
    $vfp.Visible = $false
    Write-Output ('VERSION|' + $vfp.Eval('VERSION()'))
    $program = Join-Path $env:USERPROFILE 'Documents\CopperfinCdxOrder6334-20261128\capture.prg'
    $root = Split-Path -Parent $program
    Write-Output ('USERPROFILE|' + $env:USERPROFILE)
    Write-Output ('VFP_USERPROFILE|' + $vfp.Eval("GETENV('USERPROFILE')"))
    Remove-Item -LiteralPath ($program -replace '\.prg$', '.fxp') -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath ($program -replace '\.prg$', '.err') -ErrorAction SilentlyContinue
    $vfp.DoCmd('SET DEFAULT TO "' + $root + '"')
    Write-Output ('VFP_DEFAULT|' + $vfp.Eval('SYS(5) + CURDIR()'))
    $vfp.DoCmd('DO capture.prg')
    $vfp.DoCmd('DO order-probe.prg')
    $environment = Get-Content (Join-Path $root 'environment.txt')
    if ($environment -notcontains 'complete=TRUE') {
        throw 'The VFP9 capture program did not write its completion marker.'
    }
    foreach ($name in 'cdx6334.dbf', 'cdx6334.cdx', 'order-scan.tsv', 'seek.tsv', 'set-order.tsv', 'environment.txt') {
        $path = Join-Path $root $name
        if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
            throw "The VFP9 capture did not produce $name."
        }
        $file = Get-Item -LiteralPath $path
        $hash = (Get-FileHash -Algorithm SHA256 -LiteralPath $path).Hash.ToLowerInvariant()
        Write-Output ("FILE|{0}|{1}|{2}" -f $name, $file.Length, $hash)
    }
    Write-Output ('CAPTURE|' + ($environment -join '|'))
} finally {
    $vfp.Quit()
    [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($vfp)
}
