option casemap:none

public __syscall
public __wreax

.code

__syscall PROC

    mov r10, rcx

    syscall

    ret
__syscall ENDP

__wreax PROC

    mov eax, ecx

    ret

__wreax ENDP

end