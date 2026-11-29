$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$vfp = New-Object -ComObject VisualFoxPro.Application
try {
    $vfp.Visible = $false
    $vfp.DoCmd('SET DEFAULT TO "' + $root + '"')
    $result = @('VERSION|' + $vfp.Eval('VERSION()'))
    $vfp.DoCmd('USE indexed_demo')
    $result += 'DEFAULT_ALIAS|' + $vfp.Eval('ALIAS()')
    $vfp.DoCmd('USE')
    $vfp.DoCmd('USE indexed_demo ALIAS MiXeD')
    $result += 'EXPLICIT_MIXED_ALIAS|' + $vfp.Eval('ALIAS()')
    $result += 'EXPLICIT_ALIAS_LOOKUP|' + $vfp.Eval("ALIAS('mixed')")
    $vfp.DoCmd('USE')
    [IO.File]::WriteAllLines((Join-Path $root 'alias-case-observation.txt'), $result, [Text.Encoding]::ASCII)
    $result
} finally {
    $vfp.Quit()
    [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($vfp)
}
